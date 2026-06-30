#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Framework/SlateDelegates.h"
#include "Input/Reply.h"
#include "MuseumExperienceWidget.generated.h"

class AMuseumFeatureDirector;
class SBorder;
class SEditableTextBox;
class STextBlock;
class SVerticalBox;
class UMuseumExperienceSaveGame;

UCLASS()
class MUSEUMPROJECT_API UMuseumExperienceWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetDirector(AMuseumFeatureDirector* InDirector);
	void ActivateMuseumOverlay();
	void ShowOriginalStartEnhancement(bool bShow);
	void RefreshAll();
	void NotifyWorldStation(const FString& StationId);
	void ToggleGuidePanel();
	void ToggleQuizPanel();

protected:
	virtual TSharedRef<SWidget> RebuildWidget() override;
	virtual void NativeDestruct() override;

private:
	struct FMuseumQuestion
	{
		FString Question;
		TArray<FString> Options;
		int32 CorrectIndex = 0;
		FString Explanation;
	};

	enum class EStartScreen : uint8
	{
		Main,
		Login,
		About,
		Settings,
		Credits
	};

	void BuildQuestionBank();
	void RefreshGoals();
	void RefreshVideoTitle();
	void RefreshQuiz();
	void RefreshPuzzle();
	void RefreshArtifactPanel();
	void SetStatus(const FString& Message);
	void SetInteractionPrompt(const FString& Message);
	void SetStartFeedback(const FString& Message);
	void SaveExperience();
	void LoadExperience();
	void ApplySaveGame(UMuseumExperienceSaveGame* SaveGame);
	UMuseumExperienceSaveGame* BuildSaveGame() const;
	void ShowStartScreen(EStartScreen Screen);
	void ShowGuidePanel(bool bShow);
	void ShowQuizPanel(bool bShow);
	void ShowPuzzlePanel(bool bShow);
	void ShowArchivePanel(bool bShow);
	void ShowTrialPanel(bool bShow);
	void ShowCompletionPanel(bool bShow);
	void ShowArtifactPanel(bool bShow);

	TSharedRef<SWidget> BuildStartPanel();
	TSharedRef<SWidget> BuildPromptPanel();
	TSharedRef<SWidget> BuildStartMenuPage();
	TSharedRef<SWidget> BuildLoginPage();
	TSharedRef<SWidget> BuildAboutPage();
	TSharedRef<SWidget> BuildSettingsPage();
	TSharedRef<SWidget> BuildCreditsPage();
	TSharedRef<SWidget> BuildHudPanel();
	TSharedRef<SWidget> BuildGuidePanel();
	TSharedRef<SWidget> BuildQuizPanel();
	TSharedRef<SWidget> BuildPuzzlePanel();
	TSharedRef<SWidget> BuildArchivePanel();
	TSharedRef<SWidget> BuildTrialPanel();
	TSharedRef<SWidget> BuildCompletionPanel();
	TSharedRef<SWidget> BuildArtifactPanel();
	TSharedRef<SWidget> MakePanelTitle(const FString& Title, const FString& Subtitle) const;
	TSharedRef<SWidget> MakeButton(const FString& Label, FOnClicked OnClicked, const FLinearColor& Color) const;
	TSharedRef<SWidget> MakeStampButton(const FString& StampId, const FString& Label);
	TSharedRef<SWidget> MakeArtifactInspectButton(const FString& ArtifactId, const FString& Label);

	FReply HandleShowLogin();
	FReply HandleShowAbout();
	FReply HandleShowSettings();
	FReply HandleShowCredits();
	FReply HandleBackToStartMenu();
	FReply HandleEnterMuseum();
	FReply HandleSettingPreset(FString PresetName);
	FReply HandleExitExperience();
	FReply HandleOpenGuide();
	FReply HandleOpenQuiz();
	FReply HandleOpenPuzzle();
	FReply HandleOpenArchive();
	FReply HandleOpenTrial();
	FReply HandleClosePanels();
	FReply HandleQuizAnswer(int32 OptionIndex);
	FReply HandlePuzzleToken(int32 TokenIndex);
	FReply HandleResetPuzzle();
	FReply HandleCollectStamp(FString StampId);
	FReply HandleInspectArtifact(FString ArtifactId);
	FReply HandleCollectCurrentArtifact();
	FReply HandleRouteNode(FString NodeId);
	FReply HandleTrialAction(FString ActionId);
	FReply HandleTrialReset();
	FReply HandleSaveArchive();
	FReply HandleResetArchiveSave();

	int32 GetCompletedGoalCount() const;
	int32 GetCompletionScore() const;
	FString GetVisitorDisplayName() const;
	FString GetArtifactArchiveText() const;
	FString GetArtifactTitle(const FString& ArtifactId) const;
	FString GetArtifactMeta(const FString& ArtifactId) const;
	FString GetArtifactDetail(const FString& ArtifactId) const;
	FString GetRouteText() const;
	FString GetTrialText() const;

	TWeakObjectPtr<AMuseumFeatureDirector> Director;

	TSharedPtr<SBorder> StartPanel;
	TSharedPtr<SBorder> StartContentHost;
	TSharedPtr<SBorder> HudPanel;
	TSharedPtr<SBorder> GuidePanel;
	TSharedPtr<SBorder> QuizPanel;
	TSharedPtr<SBorder> PuzzlePanel;
	TSharedPtr<SBorder> ArchivePanel;
	TSharedPtr<SBorder> TrialPanel;
	TSharedPtr<SBorder> CompletionPanel;
	TSharedPtr<SBorder> ArtifactPanel;
	TSharedPtr<SBorder> PromptPanel;
	TSharedPtr<SEditableTextBox> AccountTextBox;
	TSharedPtr<SEditableTextBox> PasswordTextBox;
	TSharedPtr<SEditableTextBox> NameTextBox;
	TSharedPtr<SEditableTextBox> RoleTextBox;
	TSharedPtr<STextBlock> StartFeedbackText;
	TSharedPtr<STextBlock> StatusText;
	TSharedPtr<STextBlock> GoalText;
	TSharedPtr<STextBlock> VideoTitleText;
	TSharedPtr<STextBlock> GuideNarrationText;
	TSharedPtr<STextBlock> QuizQuestionText;
	TSharedPtr<STextBlock> QuizProgressText;
	TSharedPtr<STextBlock> PuzzleProgressText;
	TSharedPtr<STextBlock> ArchiveText;
	TSharedPtr<STextBlock> TrialText;
	TSharedPtr<STextBlock> CompletionText;
	TSharedPtr<STextBlock> ArtifactTitleText;
	TSharedPtr<STextBlock> ArtifactMetaText;
	TSharedPtr<STextBlock> ArtifactDetailText;
	TSharedPtr<STextBlock> PromptText;
	TSharedPtr<SVerticalBox> QuizOptionsBox;

	TArray<FMuseumQuestion> Questions;
	TSet<int32> AnsweredQuestions;
	TSet<FString> CollectedStamps;
	TSet<FString> CompletedRouteNodes;
	TSet<FString> TrialBadges;
	TArray<int32> PuzzleInput;
	TArray<FString> TrialRepairOrder;

	EStartScreen CurrentStartScreen = EStartScreen::Main;
	FString CurrentGuideNarration = TEXT("数字讲解员：欢迎进入三星堆沉浸式探索馆。建议先打开导览手册，按路线完成一次完整参观。");
	FString CurrentArtifactId = TEXT("mask");
	FString LastAccountName = TEXT("guest");
	FString LoadedVisitorName;
	FString LoadedVisitorRole;
	bool bArchiveCompleted = false;
	bool bWatchedVideo = false;
	bool bPuzzleSolved = false;
	bool bTrialCompleted = false;
	int32 CurrentQuestionIndex = 0;
	int32 QuizScore = 0;
};
