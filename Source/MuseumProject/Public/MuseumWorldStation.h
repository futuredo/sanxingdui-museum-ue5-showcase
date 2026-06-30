#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MuseumWorldStation.generated.h"

class AMuseumFeatureDirector;
class UBoxComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS()
class MUSEUMPROJECT_API AMuseumWorldStation : public AActor
{
	GENERATED_BODY()

public:
	AMuseumWorldStation();

	void InitializeStation(AMuseumFeatureDirector* InDirector, const FString& InStationId, const FString& InLabel, const FLinearColor& InColor);

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UPROPERTY()
	TObjectPtr<UBoxComponent> TriggerBox;

	UPROPERTY()
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	UPROPERTY()
	TObjectPtr<UTextRenderComponent> LabelText;

	UPROPERTY()
	TObjectPtr<AMuseumFeatureDirector> Director;

	FString StationId;
	bool bHasTriggered = false;
};
