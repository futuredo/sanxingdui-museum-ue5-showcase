#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "MuseumExperienceSaveGame.generated.h"

UCLASS()
class MUSEUMPROJECT_API UMuseumExperienceSaveGame : public USaveGame
{
	GENERATED_BODY()

public:
	UPROPERTY(SaveGame)
	FString AccountName;

	UPROPERTY(SaveGame)
	FString VisitorName;

	UPROPERTY(SaveGame)
	FString VisitorRole;

	UPROPERTY(SaveGame)
	FString CurrentGuideNarration;

	UPROPERTY(SaveGame)
	TArray<FString> CollectedStamps;

	UPROPERTY(SaveGame)
	TArray<FString> CompletedRouteNodes;

	UPROPERTY(SaveGame)
	TArray<FString> TrialBadges;

	UPROPERTY(SaveGame)
	TArray<FString> TrialRepairOrder;

	UPROPERTY(SaveGame)
	TArray<int32> AnsweredQuestions;

	UPROPERTY(SaveGame)
	TArray<int32> PuzzleInput;

	UPROPERTY(SaveGame)
	bool bArchiveCompleted = false;

	UPROPERTY(SaveGame)
	bool bWatchedVideo = false;

	UPROPERTY(SaveGame)
	bool bPuzzleSolved = false;

	UPROPERTY(SaveGame)
	bool bTrialCompleted = false;

	UPROPERTY(SaveGame)
	int32 CurrentQuestionIndex = 0;

	UPROPERTY(SaveGame)
	int32 QuizScore = 0;
};
