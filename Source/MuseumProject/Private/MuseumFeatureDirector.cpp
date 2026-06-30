#include "MuseumFeatureDirector.h"

#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "Components/LightComponent.h"
#include "Engine/Engine.h"
#include "EngineUtils.h"
#include "Engine/World.h"
#include "GameFramework/InputSettings.h"
#include "GameFramework/PlayerController.h"
#include "HAL/IConsoleManager.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "MediaPlayer.h"
#include "Misc/Paths.h"
#include "MuseumExperienceWidget.h"
#include "MuseumWorldStation.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"

AMuseumFeatureDirector::AMuseumFeatureDirector()
{
	PrimaryActorTick.bCanEverTick = false;
	SetActorHiddenInGame(true);
}

void AMuseumFeatureDirector::BeginPlay()
{
	Super::BeginPlay();

	ApplyPresentationRuntimeFixes();
	DiscoverVideos();

	GetWorldTimerManager().SetTimerForNextTick(this, &AMuseumFeatureDirector::ResetMuseumMediaPlayer);
	GetWorldTimerManager().SetTimer(MediaResetTimer, this, &AMuseumFeatureDirector::ResetMuseumMediaPlayer, 1.0f, false);

	TryCreateExperienceWidget();
	BindInput();
}

void AMuseumFeatureDirector::TryCreateExperienceWidget()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (!PlayerController)
	{
		GetWorldTimerManager().SetTimerForNextTick(this, &AMuseumFeatureDirector::TryCreateExperienceWidget);
		return;
	}

	if (!ExperienceWidget)
	{
		ExperienceWidget = CreateWidget<UMuseumExperienceWidget>(PlayerController, UMuseumExperienceWidget::StaticClass());
		if (ExperienceWidget)
		{
			ExperienceWidget->SetDirector(this);
			ExperienceWidget->SetVisibility(ESlateVisibility::SelfHitTestInvisible);
			ExperienceWidget->AddToViewport(900);
			ExperienceWidget->RefreshAll();
		}
	}

	GetWorldTimerManager().SetTimer(StartWidgetPollTimer, this, &AMuseumFeatureDirector::CheckOriginalStartWidget, 0.5f, true, 0.5f);
}

void AMuseumFeatureDirector::BindInput()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (!PlayerController || bHasBoundInput)
	{
		return;
	}

	EnableInput(PlayerController);
	if (!InputComponent)
	{
		return;
	}

	InputComponent->BindKey(EKeys::H, IE_Pressed, this, &AMuseumFeatureDirector::ToggleGuide);
	InputComponent->BindKey(EKeys::J, IE_Pressed, this, &AMuseumFeatureDirector::ToggleQuiz);
	InputComponent->BindKey(EKeys::M, IE_Pressed, this, &AMuseumFeatureDirector::ToggleMouseMode);
	bHasBoundInput = true;
}

void AMuseumFeatureDirector::DiscoverVideos()
{
	VideoFiles.Reset();
	VideoFiles.Add(FPaths::ProjectContentDir() / TEXT("Movies/Vedio.mp4"));
	CurrentVideoIndex = 0;
}

void AMuseumFeatureDirector::ApplyPresentationRuntimeFixes()
{
	if (IConsoleVariable* PreviewShadowCVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.Shadow.UnbuiltPreviewInGame")))
	{
		PreviewShadowCVar->Set(0, ECVF_SetByGameSetting);
	}

	if (GEngine)
	{
		GEngine->bEnableOnScreenDebugMessages = false;
		GEngine->bEnableOnScreenDebugMessagesDisplay = false;
		GEngine->Exec(GetWorld(), TEXT("DisableAllScreenMessages"));
		GEngine->Exec(GetWorld(), TEXT("ShowFlag.PreviewShadowsIndicator 0"));
		GEngine->Exec(GetWorld(), TEXT("r.Shadow.UnbuiltPreviewInGame 0"));
	}

	DisablePreviewShadowArtifacts();
}

void AMuseumFeatureDirector::DisablePreviewShadowArtifacts()
{
	UWorld* World = GetWorld();
	if (!World)
	{
		return;
	}

	for (TActorIterator<AActor> ActorIt(World); ActorIt; ++ActorIt)
	{
		TArray<ULightComponent*> LightComponents;
		ActorIt->GetComponents(LightComponents);
		for (ULightComponent* LightComponent : LightComponents)
		{
			if (LightComponent && LightComponent->Mobility != EComponentMobility::Movable)
			{
				LightComponent->SetMobility(EComponentMobility::Movable);
			}
		}
	}
}

void AMuseumFeatureDirector::CheckOriginalStartWidget()
{
	if (bHasActivatedOverlay || !ExperienceWidget)
	{
		GetWorldTimerManager().ClearTimer(StartWidgetPollTimer);
		return;
	}

	bool bOriginalStartVisible = false;
	if (UClass* StartWidgetClass = LoadClass<UUserWidget>(nullptr, TEXT("/Game/UMG/WBP_StartGame.WBP_StartGame_C")))
	{
		TArray<UUserWidget*> FoundWidgets;
		UWidgetBlueprintLibrary::GetAllWidgetsOfClass(this, FoundWidgets, StartWidgetClass, true);
		for (UUserWidget* Widget : FoundWidgets)
		{
			if (Widget && Widget->IsVisible())
			{
				bOriginalStartVisible = true;
				break;
			}
		}
	}

	++StartWidgetPollCount;
	if (bOriginalStartVisible || StartWidgetPollCount < 3)
	{
		ExperienceWidget->ShowOriginalStartEnhancement(bOriginalStartVisible);
		return;
	}

	bHasActivatedOverlay = true;
	ExperienceWidget->ShowOriginalStartEnhancement(false);
	ExperienceWidget->ActivateMuseumOverlay();
	SetCursorForMenu(false);
	SpawnInteractiveStations();
	PlayWelcomeBroadcast();
	GetWorldTimerManager().ClearTimer(StartWidgetPollTimer);
}

void AMuseumFeatureDirector::PlayWelcomeBroadcast()
{
	USoundBase* WelcomeSound = LoadObject<USoundBase>(nullptr, TEXT("/Game/Sound/Dub/Introduce.Introduce"));
	if (WelcomeSound)
	{
		UGameplayStatics::PlaySound2D(this, WelcomeSound, 0.85f);
	}
}

FString AMuseumFeatureDirector::GetCurrentVideoTitle() const
{
	if (VideoFiles.IsValidIndex(CurrentVideoIndex))
	{
		return FPaths::GetBaseFilename(VideoFiles[CurrentVideoIndex]);
	}

	return TEXT("未找到视频");
}

void AMuseumFeatureDirector::ToggleGuide()
{
	if (ExperienceWidget)
	{
		ExperienceWidget->ToggleGuidePanel();
	}
}

void AMuseumFeatureDirector::ToggleQuiz()
{
	if (ExperienceWidget)
	{
		ExperienceWidget->ToggleQuizPanel();
	}
}

void AMuseumFeatureDirector::ToggleMouseMode()
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (!PlayerController)
	{
		return;
	}

	SetCursorForMenu(!PlayerController->bShowMouseCursor);
}

void AMuseumFeatureDirector::NotifyWidgetEnteredMuseum()
{
	SetCursorForMenu(false);
	SpawnInteractiveStations();
}

void AMuseumFeatureDirector::HandleWorldStationVisited(const FString& StationId)
{
	if (ExperienceWidget)
	{
		ExperienceWidget->NotifyWorldStation(StationId);
	}
}

void AMuseumFeatureDirector::SpawnInteractiveStations()
{
	if (bHasSpawnedStations)
	{
		return;
	}

	APawn* Pawn = UGameplayStatics::GetPlayerPawn(this, 0);
	UWorld* World = GetWorld();
	if (!Pawn || !World)
	{
		GetWorldTimerManager().SetTimerForNextTick(this, &AMuseumFeatureDirector::SpawnInteractiveStations);
		return;
	}

	const FVector Origin = Pawn->GetActorLocation();
	FVector Forward = Pawn->GetActorForwardVector();
	FVector Right = Pawn->GetActorRightVector();
	Forward.Z = 0.0f;
	Right.Z = 0.0f;
	Forward.Normalize();
	Right.Normalize();

	struct FStationSpec
	{
		FString Id;
		FString Label;
		FVector Offset;
		FLinearColor Color;
	};

	const TArray<FStationSpec> Specs = {
		{ TEXT("mask_zone"), TEXT("面具展区\n走近打卡"), Forward * 520.0f + Right * -420.0f, FLinearColor(0.98f, 0.72f, 0.22f, 1.0f) },
		{ TEXT("tree_zone"), TEXT("神树展区\n走近打卡"), Forward * 760.0f + Right * 0.0f, FLinearColor(0.18f, 0.72f, 0.54f, 1.0f) },
		{ TEXT("cinema"), TEXT("影厅入口\n走近记录"), Forward * 520.0f + Right * 420.0f, FLinearColor(0.62f, 0.80f, 1.0f, 1.0f) },
		{ TEXT("trial"), TEXT("古蜀互动剧场\n走近进入"), Forward * 1040.0f + Right * -300.0f, FLinearColor(0.95f, 0.32f, 0.18f, 1.0f) },
		{ TEXT("archive"), TEXT("探索档案台\n走近查看"), Forward * 1040.0f + Right * 300.0f, FLinearColor(1.0f, 0.90f, 0.35f, 1.0f) }
	};

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	for (const FStationSpec& Spec : Specs)
	{
		const FVector Location = Origin + Spec.Offset + FVector(0.0f, 0.0f, 80.0f);
		const FRotator Rotation = (Origin - Location).Rotation();
		AMuseumWorldStation* Station = World->SpawnActor<AMuseumWorldStation>(AMuseumWorldStation::StaticClass(), Location, Rotation, SpawnParams);
		if (Station)
		{
			Station->InitializeStation(this, Spec.Id, Spec.Label, Spec.Color);
			SpawnedStations.Add(Station);
		}
	}

	bHasSpawnedStations = true;
	if (ExperienceWidget)
	{
		ExperienceWidget->NotifyWorldStation(TEXT("entry"));
	}
}

void AMuseumFeatureDirector::ResetMuseumMediaPlayer()
{
	UMediaPlayer* MediaPlayer = LoadObject<UMediaPlayer>(nullptr, TEXT("/Game/Movies/Movies/MediaPlayer.MediaPlayer"));
	if (MediaPlayer)
	{
		MediaPlayer->Close();
	}
}

void AMuseumFeatureDirector::SetCursorForMenu(bool bMenuOpen)
{
	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	if (!PlayerController)
	{
		return;
	}

	PlayerController->bShowMouseCursor = bMenuOpen;

	if (bMenuOpen)
	{
		FInputModeGameAndUI InputMode;
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		InputMode.SetHideCursorDuringCapture(false);
		PlayerController->SetInputMode(InputMode);
	}
	else
	{
		PlayerController->SetInputMode(FInputModeGameOnly());
	}
}
