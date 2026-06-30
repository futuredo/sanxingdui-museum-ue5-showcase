#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MuseumFeatureDirector.generated.h"

class UMuseumExperienceWidget;
class AMuseumWorldStation;

UCLASS()
class MUSEUMPROJECT_API AMuseumFeatureDirector : public AActor
{
	GENERATED_BODY()

public:
	AMuseumFeatureDirector();

	virtual void BeginPlay() override;

	UFUNCTION(BlueprintCallable, Category = "Museum Experience")
	void PlayWelcomeBroadcast();

	UFUNCTION(BlueprintCallable, Category = "Museum Experience")
	void ToggleGuide();

	UFUNCTION(BlueprintCallable, Category = "Museum Experience")
	void ToggleQuiz();

	UFUNCTION(BlueprintCallable, Category = "Museum Experience")
	void ToggleMouseMode();

	const TArray<FString>& GetVideoFiles() const { return VideoFiles; }
	FString GetCurrentVideoTitle() const;

	void NotifyWidgetEnteredMuseum();
	void HandleWorldStationVisited(const FString& StationId);

private:
	void TryCreateExperienceWidget();
	void BindInput();
	void DiscoverVideos();
	void ApplyPresentationRuntimeFixes();
	void DisablePreviewShadowArtifacts();
	void CheckOriginalStartWidget();
	void SpawnInteractiveStations();
	void ResetMuseumMediaPlayer();
	void SetCursorForMenu(bool bMenuOpen);

	UPROPERTY()
	TObjectPtr<UMuseumExperienceWidget> ExperienceWidget;

	UPROPERTY()
	TArray<FString> VideoFiles;

	UPROPERTY()
	TArray<TObjectPtr<AMuseumWorldStation>> SpawnedStations;

	int32 CurrentVideoIndex = INDEX_NONE;
	int32 StartWidgetPollCount = 0;
	bool bHasBoundInput = false;
	bool bHasSpawnedStations = false;
	bool bHasActivatedOverlay = false;

	FTimerHandle StartWidgetPollTimer;
	FTimerHandle MediaResetTimer;
};
