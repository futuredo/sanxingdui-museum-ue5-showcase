#include "MuseumWorldStation.h"

#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "GameFramework/Pawn.h"
#include "Materials/MaterialInterface.h"
#include "MuseumFeatureDirector.h"

AMuseumWorldStation::AMuseumWorldStation()
{
	PrimaryActorTick.bCanEverTick = false;

	TriggerBox = CreateDefaultSubobject<UBoxComponent>(TEXT("TriggerBox"));
	SetRootComponent(TriggerBox);
	TriggerBox->SetBoxExtent(FVector(150.0f, 150.0f, 120.0f));
	TriggerBox->SetCollisionProfileName(TEXT("Trigger"));
	TriggerBox->OnComponentBeginOverlap.AddDynamic(this, &AMuseumWorldStation::HandleOverlap);

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(TriggerBox);
	BaseMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
	BaseMesh->SetRelativeScale3D(FVector(1.2f, 1.2f, 0.16f));
	BaseMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BaseMesh->SetHiddenInGame(true);
	BaseMesh->SetVisibility(false);

	LabelText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("LabelText"));
	LabelText->SetupAttachment(TriggerBox);
	LabelText->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f));
	LabelText->SetRelativeRotation(FRotator(0.0f, 180.0f, 0.0f));
	LabelText->SetHorizontalAlignment(EHTA_Center);
	LabelText->SetVerticalAlignment(EVRTA_TextCenter);
	LabelText->SetWorldSize(42.0f);
	LabelText->SetTextRenderColor(FColor(255, 210, 90));
	LabelText->SetHiddenInGame(true);
	LabelText->SetVisibility(false);
}

void AMuseumWorldStation::InitializeStation(AMuseumFeatureDirector* InDirector, const FString& InStationId, const FString& InLabel, const FLinearColor& InColor)
{
	Director = InDirector;
	StationId = InStationId;
	bHasTriggered = false;

	if (LabelText)
	{
		LabelText->SetText(FText::FromString(InLabel));
		LabelText->SetTextRenderColor(InColor.ToFColor(true));
	}
}

void AMuseumWorldStation::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHasTriggered || !OtherActor || !OtherActor->IsA<APawn>() || !Director)
	{
		return;
	}

	bHasTriggered = true;
	Director->HandleWorldStationVisited(StationId);
}
