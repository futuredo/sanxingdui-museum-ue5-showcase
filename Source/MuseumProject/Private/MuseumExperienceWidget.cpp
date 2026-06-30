#include "MuseumExperienceWidget.h"

#include "Kismet/GameplayStatics.h"
#include "MuseumFeatureDirector.h"
#include "MuseumExperienceSaveGame.h"
#include "Styling/CoreStyle.h"
#include "Widgets/Input/SButton.h"
#include "Widgets/Input/SEditableTextBox.h"
#include "Widgets/Layout/SBorder.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SGridPanel.h"
#include "Widgets/SOverlay.h"
#include "Widgets/Layout/SScrollBox.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"
#include "HAL/PlatformMisc.h"

namespace
{
	FSlateFontInfo MuseumFont(int32 Size, const FName Typeface = TEXT("Regular"))
	{
		return FCoreStyle::GetDefaultFontStyle(Typeface, Size);
	}

	const FLinearColor PanelBg(0.018f, 0.018f, 0.014f, 0.97f);
	const FLinearColor PanelBgLight(0.130f, 0.095f, 0.045f, 0.98f);
	const FLinearColor Gold(0.96f, 0.68f, 0.22f, 1.0f);
	const FLinearColor Jade(0.16f, 0.58f, 0.46f, 1.0f);
	const FLinearColor Cinnabar(0.70f, 0.18f, 0.10f, 1.0f);
	const FLinearColor TextPrimary(1.0f, 0.96f, 0.84f, 1.0f);
	const FLinearColor TextSecondary(0.92f, 0.84f, 0.64f, 1.0f);
	const FLinearColor TextSoft(0.72f, 0.92f, 0.82f, 1.0f);
	const FString SaveSlotName(TEXT("SanxingduiMuseumArchive"));
	constexpr int32 SaveUserIndex = 0;
}

void UMuseumExperienceWidget::SetDirector(AMuseumFeatureDirector* InDirector)
{
	Director = InDirector;
}

void UMuseumExperienceWidget::ActivateMuseumOverlay()
{
	bArchiveCompleted = true;
	if (StartPanel)
	{
		StartPanel->SetVisibility(EVisibility::Collapsed);
	}
	if (HudPanel)
	{
		HudPanel->SetVisibility(EVisibility::Visible);
	}
	SetStatus(TEXT("数字导览已启动。按 H 打开导览手册，或走近场景中的互动站点。"));
	RefreshAll();
}

void UMuseumExperienceWidget::ShowOriginalStartEnhancement(bool bShow)
{
	if (StartPanel)
	{
		StartPanel->SetVisibility(bShow ? EVisibility::HitTestInvisible : EVisibility::Collapsed);
	}
}

TSharedRef<SWidget> UMuseumExperienceWidget::RebuildWidget()
{
	BuildQuestionBank();
	LoadExperience();

	TSharedRef<SOverlay> Root = SNew(SOverlay)
	+ SOverlay::Slot()
	.HAlign(HAlign_Right)
	.VAlign(VAlign_Top)
	.Padding(FMargin(0.0f, 24.0f, 24.0f, 0.0f))
	[
		BuildHudPanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Right)
	.VAlign(VAlign_Center)
	.Padding(FMargin(0.0f, 0.0f, 34.0f, 0.0f))
	[
		BuildGuidePanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Center)
	.VAlign(VAlign_Center)
	[
		BuildQuizPanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Center)
	.VAlign(VAlign_Center)
	[
		BuildPuzzlePanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Center)
	.VAlign(VAlign_Center)
	[
		BuildArchivePanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Center)
	.VAlign(VAlign_Center)
	[
		BuildTrialPanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Center)
	.VAlign(VAlign_Center)
	[
		BuildCompletionPanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Center)
	.VAlign(VAlign_Center)
	[
		BuildArtifactPanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Center)
	.VAlign(VAlign_Bottom)
	.Padding(FMargin(0.0f, 0.0f, 0.0f, 32.0f))
	[
		BuildPromptPanel()
	]
	+ SOverlay::Slot()
	.HAlign(HAlign_Fill)
	.VAlign(VAlign_Fill)
	[
		BuildStartPanel()
	];

	RefreshAll();
	return Root;
}

void UMuseumExperienceWidget::NativeDestruct()
{
	Director.Reset();
	Super::NativeDestruct();
}

void UMuseumExperienceWidget::BuildQuestionBank()
{
	if (Questions.Num() > 0)
	{
		return;
	}

	Questions.Add({ TEXT("三星堆最具代表性的青铜面具，常被称为哪一种形象？"),
		{ TEXT("纵目面具"), TEXT("鱼纹面具"), TEXT("兽首鼎"), TEXT("玉琮") }, 0,
		TEXT("纵目、宽耳与夸张轮廓是三星堆视觉记忆中最醒目的符号之一。") });
	Questions.Add({ TEXT("三星堆遗址主要位于今天的哪个省？"),
		{ TEXT("陕西"), TEXT("四川"), TEXT("河南"), TEXT("浙江") }, 1,
		TEXT("三星堆位于四川广汉，是古蜀文明的重要遗址。") });
	Questions.Add({ TEXT("青铜神树常被用于表达哪类想象？"),
		{ TEXT("航海地图"), TEXT("天地沟通与太阳崇拜"), TEXT("农具目录"), TEXT("城市排水") }, 1,
		TEXT("神树、神鸟与太阳意象共同构成了古蜀宇宙观的线索。") });
	Questions.Add({ TEXT("参观展馆时，最适合怎样理解文物？"),
		{ TEXT("只看大小"), TEXT("只看价格"), TEXT("结合造型、材料、祭祀与生活背景"), TEXT("只记年代") }, 2,
		TEXT("把造型、工艺和使用场景连起来，文物才会变成可理解的故事。") });
	Questions.Add({ TEXT("三星堆金面具、青铜面具等形象最适合放在哪类展示叙事中？"),
		{ TEXT("古蜀祭祀与身份象征"), TEXT("现代交通"), TEXT("海洋贸易"), TEXT("近代工业") }, 0,
		TEXT("夸张面部造型、金面罩和青铜铸造共同指向礼仪、权力和精神信仰。") });
	Questions.Add({ TEXT("数字展馆加入互动目标的主要作用是什么？"),
		{ TEXT("遮住文物"), TEXT("让参观者形成清晰探索路线"), TEXT("减少信息"), TEXT("替代全部讲解") }, 1,
		TEXT("任务、打卡和反馈能帮助参观者把零散展品组织成一次完整参观体验。") });
	Questions.Add({ TEXT("影厅视频在展馆体验中更适合承担什么功能？"),
		{ TEXT("补充背景叙事"), TEXT("关闭声音"), TEXT("阻止移动"), TEXT("隐藏展品") }, 0,
		TEXT("视频适合承载遗址背景、考古过程和文化意义，和展品交互互相补充。") });
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildStartPanel()
{
	return SAssignNew(StartPanel, SBorder)
	.BorderBackgroundColor(FLinearColor::Transparent)
	.Padding(FMargin(42.0f, 34.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SOverlay)
		+ SOverlay::Slot()
		.HAlign(HAlign_Left)
		.VAlign(VAlign_Top)
		[
			SAssignNew(StartContentHost, SBorder)
			.BorderBackgroundColor(FLinearColor(0.018f, 0.018f, 0.014f, 0.90f))
			.Padding(FMargin(20.0f))
			[
				BuildStartMenuPage()
				]
			]
			+ SOverlay::Slot()
			.HAlign(HAlign_Right)
			.VAlign(VAlign_Top)
			[
				SNew(SBorder)
				.BorderBackgroundColor(FLinearColor(0.018f, 0.028f, 0.024f, 0.90f))
				.Padding(FMargin(18.0f))
				[
					SNew(SBox)
					.WidthOverride(360.0f)
					[
						SNew(SVerticalBox)
						+ SVerticalBox::Slot().AutoHeight()
						[
							SNew(STextBlock)
							.Text(FText::FromString(TEXT("展馆信息")))
							.Font(MuseumFont(22, TEXT("Bold")))
							.ColorAndOpacity(Gold)
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 10.0f, 0.0f, 0.0f))
						[
							SNew(STextBlock)
							.Text(FText::FromString(TEXT("核心体验：3D 展馆漫游、数字导览、知识问答、文物打卡、神纹译码、古蜀互动剧场。")))
							.Font(MuseumFont(16))
							.ColorAndOpacity(TextPrimary)
							.AutoWrapText(true)
						]
						+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
						[
							SNew(STextBlock)
							.Text(FText::FromString(TEXT("入馆后：H 打开导览，J 打开问答，M 切换鼠标；影厅保留原项目宣传片 Vedio 的原有播放交互。")))
							.Font(MuseumFont(16))
							.ColorAndOpacity(TextSecondary)
							.AutoWrapText(true)
						]
					]
				]
			]
		];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildPromptPanel()
{
	return SAssignNew(PromptPanel, SBorder)
	.BorderBackgroundColor(FLinearColor(0.012f, 0.018f, 0.016f, 0.94f))
	.Padding(FMargin(22.0f, 12.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(620.0f)
		[
			SAssignNew(PromptText, STextBlock)
			.Font(MuseumFont(17, TEXT("Bold")))
			.ColorAndOpacity(Gold)
			.AutoWrapText(true)
			.Justification(ETextJustify::Center)
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildStartMenuPage()
{
	return SNew(SBox)
	.WidthOverride(430.0f)
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("三星堆沉浸式探索馆")))
			.Font(MuseumFont(32, TEXT("Bold")))
			.ColorAndOpacity(Gold)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 8.0f, 0.0f, 14.0f))
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("项目背景：以三星堆古蜀文明为主题，融合三维展馆、影厅、文物打卡、知识问答与互动试炼。")))
			.Font(MuseumFont(16))
			.ColorAndOpacity(TextSecondary)
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 14.0f))
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("项目意义：让参观者从被动浏览转为主动探索，在完成任务的过程中理解青铜面具、神树、神鸟等文化符号。")))
			.Font(MuseumFont(16))
			.ColorAndOpacity(TextPrimary)
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("制作人：成都东软学院 - 虚拟现实技术 - 宋子涵\n设置提示：进入展馆后按 H 打开导览，J 打开问答，M 显示或隐藏鼠标。")))
			.Font(MuseumFont(16))
			.ColorAndOpacity(TextSecondary)
			.AutoWrapText(true)
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildLoginPage()
{
	return SNew(SBox)
	.WidthOverride(560.0f)
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			MakePanelTitle(TEXT("账号登录"), TEXT("登录后生成你的数字入园档案，并播放欢迎播报。"))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 20.0f, 0.0f, 6.0f))
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("账号"))).Font(MuseumFont(17, TEXT("Bold"))).ColorAndOpacity(TextPrimary)
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SAssignNew(AccountTextBox, SEditableTextBox)
			.Text(FText::FromString(LastAccountName.IsEmpty() ? TEXT("guest") : LastAccountName))
			.HintText(FText::FromString(TEXT("输入账号")))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 14.0f, 0.0f, 6.0f))
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("密码"))).Font(MuseumFont(17, TEXT("Bold"))).ColorAndOpacity(TextPrimary)
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SAssignNew(PasswordTextBox, SEditableTextBox)
			.Text(FText::FromString(TEXT("123456")))
			.HintText(FText::FromString(TEXT("输入密码")))
			.IsPassword(true)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 14.0f, 0.0f, 6.0f))
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("参观者昵称"))).Font(MuseumFont(17, TEXT("Bold"))).ColorAndOpacity(TextPrimary)
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SAssignNew(NameTextBox, SEditableTextBox)
			.Text(FText::FromString(LoadedVisitorName.IsEmpty() ? TEXT("古蜀访客") : LoadedVisitorName))
			.HintText(FText::FromString(TEXT("填写你的名字")))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 14.0f, 0.0f, 6.0f))
		[
			SNew(STextBlock).Text(FText::FromString(TEXT("探索身份"))).Font(MuseumFont(17, TEXT("Bold"))).ColorAndOpacity(TextPrimary)
		]
		+ SVerticalBox::Slot().AutoHeight()
		[
			SAssignNew(RoleTextBox, SEditableTextBox)
			.Text(FText::FromString(LoadedVisitorRole.IsEmpty() ? TEXT("青铜文明调查员") : LoadedVisitorRole))
			.HintText(FText::FromString(TEXT("例如：学生 / 调查员 / 讲解员")))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 0.0f))
		[
			SAssignNew(StartFeedbackText, STextBlock)
			.Font(MuseumFont(16, TEXT("Bold")))
			.ColorAndOpacity(Gold)
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 0.0f))
		[
			MakeButton(TEXT("登录并进入展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleEnterMuseum), Gold)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 10.0f, 0.0f, 0.0f))
		[
			MakeButton(TEXT("返回主菜单"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleBackToStartMenu), PanelBgLight)
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildAboutPage()
{
	return SNew(SBox)
	.WidthOverride(760.0f)
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			MakePanelTitle(TEXT("项目背景与意义"), TEXT("面向三星堆文化数字化展示的沉浸式交互实验。"))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 20.0f, 0.0f, 0.0f))
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("项目背景\n三星堆遗址展示了独特的古蜀文明面貌，青铜面具、神树、金器与玉器共同构成了强烈的视觉符号。本项目希望把传统静态展陈转化为可探索、可反馈、可完成目标的数字展馆体验。\n\n项目意义\n通过三维展馆、视频影厅、互动问答、文物打卡和符号解谜，让参观者在游玩中理解三星堆文化意象，提升文化传播的参与感、记忆点和教学展示价值。\n\n体验目标\n从“看展”升级为“完成一次古蜀探索任务”：登录建档、领取目标、观看影片、回答问题、点亮文物印记，最终生成完整探索档案。")))
			.Font(MuseumFont(18))
			.ColorAndOpacity(TextPrimary)
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 24.0f, 0.0f, 0.0f))
		[
			MakeButton(TEXT("返回主菜单"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleBackToStartMenu), PanelBgLight)
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildSettingsPage()
{
	return SNew(SBox)
	.WidthOverride(620.0f)
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			MakePanelTitle(TEXT("游戏设置"), TEXT("演示版提供快速预设，后续可继续接入音量、画质和灵敏度实际参数。"))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 20.0f, 0.0f, 10.0f))
		[
			MakeButton(TEXT("沉浸模式：隐藏多余提示"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleSettingPreset, FString(TEXT("沉浸模式已准备：进入展馆后只保留右上角目标看板。"))), Jade)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
		[
			MakeButton(TEXT("教学模式：保留快捷键提示"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleSettingPreset, FString(TEXT("教学模式已准备：H/J/M 快捷键会在导览手册中提示。"))), Gold)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
		[
			MakeButton(TEXT("影厅模式：保留原始播放交互"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleSettingPreset, FString(TEXT("影厅模式已准备：新增系统只记录影厅节点，不接管原项目视频播放。"))), Cinnabar)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
		[
			SAssignNew(StartFeedbackText, STextBlock)
			.Font(MuseumFont(16, TEXT("Bold")))
			.ColorAndOpacity(Gold)
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 20.0f, 0.0f, 0.0f))
		[
			MakeButton(TEXT("返回主菜单"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleBackToStartMenu), PanelBgLight)
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildCreditsPage()
{
	return SNew(SBox)
	.WidthOverride(620.0f)
	[
		SNew(SVerticalBox)
		+ SVerticalBox::Slot().AutoHeight()
		[
			MakePanelTitle(TEXT("制作信息"), TEXT("三星堆沉浸式探索馆课程展示项目。"))
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 22.0f, 0.0f, 0.0f))
		[
			SNew(STextBlock)
			.Text(FText::FromString(TEXT("制作人\n成都东软学院 - 虚拟现实技术 - 宋子涵\n\n内容模块\n数字展馆导览 / 影厅节点记录 / 文物检视与打卡 / 知识问答 / 神纹译码 / 探索目标系统\n\n交互定位\n让参观者从被动浏览转为主动探索，在完成任务的过程中建立对三星堆文化符号的整体认识。")))
			.Font(MuseumFont(19))
			.ColorAndOpacity(TextPrimary)
			.AutoWrapText(true)
		]
		+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 24.0f, 0.0f, 0.0f))
		[
			MakeButton(TEXT("返回主菜单"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleBackToStartMenu), PanelBgLight)
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildHudPanel()
{
	return SAssignNew(HudPanel, SBorder)
	.BorderBackgroundColor(PanelBg)
	.Padding(FMargin(16.0f))
	[
		SNew(SBox)
			.WidthOverride(360.0f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(STextBlock).Text(FText::FromString(TEXT("探索目标"))).Font(MuseumFont(24, TEXT("Bold"))).ColorAndOpacity(Gold)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 8.0f, 0.0f, 10.0f))
			[
				SAssignNew(GoalText, STextBlock).Font(MuseumFont(16, TEXT("Bold"))).ColorAndOpacity(TextPrimary).AutoWrapText(true)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 10.0f))
			[
				SAssignNew(VideoTitleText, STextBlock).Font(MuseumFont(15, TEXT("Bold"))).ColorAndOpacity(TextSoft).AutoWrapText(true)
			]
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(SGridPanel)
				+ SGridPanel::Slot(0, 0).Padding(2.0f)
				[
					MakeButton(TEXT("导览 H"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleOpenGuide), Jade)
				]
				+ SGridPanel::Slot(1, 0).Padding(2.0f)
				[
					MakeButton(TEXT("问答 J"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleOpenQuiz), Cinnabar)
				]
					+ SGridPanel::Slot(0, 1).Padding(2.0f)
					[
						MakeButton(TEXT("档案"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleOpenArchive), Gold)
					]
					+ SGridPanel::Slot(1, 1).Padding(2.0f)
					[
						MakeButton(TEXT("互动剧场"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleOpenTrial), Cinnabar)
					]
					+ SGridPanel::Slot(0, 2).Padding(2.0f)
					[
						MakeButton(TEXT("结算"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleRouteNode, FString(TEXT("finale"))), Gold)
					]
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 10.0f, 0.0f, 0.0f))
			[
				SAssignNew(StatusText, STextBlock).Font(MuseumFont(15, TEXT("Bold"))).ColorAndOpacity(Gold).AutoWrapText(true)
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildGuidePanel()
{
	return SAssignNew(GuidePanel, SBorder)
	.BorderBackgroundColor(PanelBg)
	.Padding(FMargin(20.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(580.0f)
		.MaxDesiredHeight(720.0f)
		[
			SNew(SScrollBox)
			+ SScrollBox::Slot()
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakePanelTitle(TEXT("古蜀探索手册"), TEXT("玩法说明：按路线按钮或走近场景触发点推进进度；文物可直接点亮，也可以先打开检视卡查看说明。"))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 14.0f, 0.0f, 8.0f))
				[
					SAssignNew(GuideNarrationText, STextBlock)
					.Text(FText::FromString(CurrentGuideNarration))
					.Font(MuseumFont(17))
					.ColorAndOpacity(TextSecondary)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 10.0f, 0.0f, 6.0f))
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("参观路线")))
					.Font(MuseumFont(21, TEXT("Bold")))
					.ColorAndOpacity(Gold)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakeButton(TEXT("1. 入口大厅：领取探索任务"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleRouteNode, FString(TEXT("entry"))), CompletedRouteNodes.Contains(TEXT("entry")) ? Gold : Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("2. 面具展区：观察纵目符号"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleRouteNode, FString(TEXT("mask_zone"))), CompletedRouteNodes.Contains(TEXT("mask_zone")) ? Gold : Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("3. 神树展区：理解天地想象"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleRouteNode, FString(TEXT("tree_zone"))), CompletedRouteNodes.Contains(TEXT("tree_zone")) ? Gold : Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("4. 影厅：记录考古背景"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleRouteNode, FString(TEXT("cinema"))), CompletedRouteNodes.Contains(TEXT("cinema")) ? Gold : Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("5. 终章：完成知识回收"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleRouteNode, FString(TEXT("finale"))), CompletedRouteNodes.Contains(TEXT("finale")) ? Gold : Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 16.0f, 0.0f, 6.0f))
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("文物打卡")))
					.Font(MuseumFont(21, TEXT("Bold")))
					.ColorAndOpacity(Gold)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(3.0f)
					[
						MakeStampButton(TEXT("mask"), TEXT("点亮：青铜纵目面具"))
					]
					+ SGridPanel::Slot(1, 0).Padding(3.0f)
					[
						MakeArtifactInspectButton(TEXT("mask"), TEXT("青铜纵目面具"))
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(3.0f)
					[
						MakeStampButton(TEXT("tree"), TEXT("点亮：青铜神树"))
					]
					+ SGridPanel::Slot(1, 0).Padding(3.0f)
					[
						MakeArtifactInspectButton(TEXT("tree"), TEXT("青铜神树"))
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(3.0f)
					[
						MakeStampButton(TEXT("sun"), TEXT("点亮：太阳轮与神鸟"))
					]
					+ SGridPanel::Slot(1, 0).Padding(3.0f)
					[
						MakeArtifactInspectButton(TEXT("sun"), TEXT("太阳轮与神鸟"))
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 6.0f))
				[
					SNew(STextBlock)
					.Text(FText::FromString(TEXT("互动入口")))
					.Font(MuseumFont(21, TEXT("Bold")))
					.ColorAndOpacity(Gold)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakeButton(TEXT("打开神纹译码小游戏"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleOpenPuzzle), Cinnabar)
					]
					+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 8.0f, 0.0f, 0.0f))
					[
						MakeButton(TEXT("进入古蜀互动剧场"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleOpenTrial), Gold)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 0.0f))
				[
					SNew(STextBlock)
						.Text(FText::FromString(TEXT("提示：E 仍保留给原项目内的展品交互。新增快捷键：H 导览，J 问答，M 显示/隐藏鼠标。新增系统不再接管影厅视频播放。")))
					.Font(MuseumFont(16))
					.ColorAndOpacity(TextSecondary)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("关闭面板"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), PanelBgLight)
				]
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildQuizPanel()
{
	return SAssignNew(QuizPanel, SBorder)
	.BorderBackgroundColor(PanelBg)
	.Padding(FMargin(24.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(720.0f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				MakePanelTitle(TEXT("三星堆知识问答"), TEXT("玩法说明：依次选择答案，系统会在右上角状态栏反馈解析；答对 3 题或完成全部题目即可计入目标。"))
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
			[
				MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 8.0f))
			[
				SAssignNew(QuizProgressText, STextBlock).Font(MuseumFont(17, TEXT("Bold"))).ColorAndOpacity(Gold)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 0.0f, 0.0f, 14.0f))
			[
				SAssignNew(QuizQuestionText, STextBlock).Font(MuseumFont(23, TEXT("Bold"))).ColorAndOpacity(TextPrimary).AutoWrapText(true)
			]
			+ SVerticalBox::Slot().AutoHeight()
			[
				SAssignNew(QuizOptionsBox, SVerticalBox)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 0.0f))
			[
				MakeButton(TEXT("关闭问答"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), PanelBgLight)
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildPuzzlePanel()
{
	return SAssignNew(PuzzlePanel, SBorder)
	.BorderBackgroundColor(PanelBg)
	.Padding(FMargin(24.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(690.0f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				MakePanelTitle(TEXT("神纹译码"), TEXT("玩法说明：点击四个符号组成正确顺序。线索是“太阳引路，神鸟传讯，神树通天，纵目见证”。输入错误会自动清空重来。"))
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
			[
				MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 16.0f, 0.0f, 12.0f))
			[
				SAssignNew(PuzzleProgressText, STextBlock).Font(MuseumFont(18, TEXT("Bold"))).ColorAndOpacity(Gold).AutoWrapText(true)
			]
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(SGridPanel)
				+ SGridPanel::Slot(0, 0).Padding(4.0f)
				[
					MakeButton(TEXT("日"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandlePuzzleToken, 0), Gold)
				]
				+ SGridPanel::Slot(1, 0).Padding(4.0f)
				[
					MakeButton(TEXT("鸟"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandlePuzzleToken, 1), Jade)
				]
				+ SGridPanel::Slot(2, 0).Padding(4.0f)
				[
					MakeButton(TEXT("目"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandlePuzzleToken, 2), Cinnabar)
				]
				+ SGridPanel::Slot(3, 0).Padding(4.0f)
				[
					MakeButton(TEXT("树"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandlePuzzleToken, 3), PanelBgLight)
				]
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 0.0f))
			[
				SNew(SGridPanel)
				+ SGridPanel::Slot(0, 0).Padding(3.0f)
				[
					MakeButton(TEXT("重置"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleResetPuzzle), PanelBgLight)
				]
				+ SGridPanel::Slot(1, 0).Padding(3.0f)
				[
					MakeButton(TEXT("关闭"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), PanelBgLight)
				]
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildArchivePanel()
{
	return SAssignNew(ArchivePanel, SBorder)
	.BorderBackgroundColor(FLinearColor(0.025f, 0.035f, 0.030f, 0.96f))
	.Padding(FMargin(24.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(760.0f)
		.MaxDesiredHeight(720.0f)
		[
			SNew(SScrollBox)
			+ SScrollBox::Slot()
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakePanelTitle(TEXT("我的古蜀探索档案"), TEXT("功能说明：查看当前探索进度，保存本地档案，清空重开，或生成终章结算。再次进入项目会读取已保存进度。"))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 18.0f))
				[
					SAssignNew(ArchiveText, STextBlock)
					.Text(FText::FromString(GetArtifactArchiveText()))
					.Font(MuseumFont(17))
					.ColorAndOpacity(TextPrimary)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakeButton(TEXT("生成终章结算"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleRouteNode, FString(TEXT("finale"))), Gold)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 10.0f, 0.0f, 0.0f))
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(4.0f)
					[
						MakeButton(TEXT("保存档案"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleSaveArchive), Jade)
					]
					+ SGridPanel::Slot(1, 0).Padding(4.0f)
					[
						MakeButton(TEXT("清空本地档案"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleResetArchiveSave), Cinnabar)
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 10.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("关闭档案"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), PanelBgLight)
				]
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildTrialPanel()
{
	return SAssignNew(TrialPanel, SBorder)
	.BorderBackgroundColor(FLinearColor(0.010f, 0.020f, 0.025f, 0.97f))
	.Padding(FMargin(26.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(820.0f)
		.MaxDesiredHeight(760.0f)
		[
			SNew(SScrollBox)
			+ SScrollBox::Slot()
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakePanelTitle(TEXT("古蜀互动剧场"), TEXT("玩法说明：完成 3 个小任务。考古探方选择最有记录价值的区域；祭仪按日、鸟、树顺序；修复按清理、拼合、加固顺序。"))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 14.0f))
				[
					SAssignNew(TrialText, STextBlock)
					.Text(FText::FromString(GetTrialText()))
					.Font(MuseumFont(17))
					.ColorAndOpacity(TextPrimary)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 6.0f))
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("考古探方：选择最适合优先记录的区域"))).Font(MuseumFont(21, TEXT("Bold"))).ColorAndOpacity(Gold)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(4.0f)
					[
						MakeButton(TEXT("A 区：扰动土层"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("dig_a"))), PanelBgLight)
					]
					+ SGridPanel::Slot(1, 0).Padding(4.0f)
					[
						MakeButton(TEXT("B 区：灰坑边缘"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("dig_b"))), Jade)
					]
					+ SGridPanel::Slot(2, 0).Padding(4.0f)
					[
						MakeButton(TEXT("C 区：现代填土"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("dig_c"))), PanelBgLight)
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 6.0f))
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("神树祭仪：按 日 -> 鸟 -> 树 点亮符号"))).Font(MuseumFont(21, TEXT("Bold"))).ColorAndOpacity(Gold)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(4.0f)
					[
						MakeButton(TEXT("日"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("ritual_sun"))), Gold)
					]
					+ SGridPanel::Slot(1, 0).Padding(4.0f)
					[
						MakeButton(TEXT("鸟"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("ritual_bird"))), Jade)
					]
					+ SGridPanel::Slot(2, 0).Padding(4.0f)
					[
						MakeButton(TEXT("树"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("ritual_tree"))), Cinnabar)
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 6.0f))
				[
					SNew(STextBlock).Text(FText::FromString(TEXT("青铜修复：按 清理 -> 拼合 -> 加固 完成修复"))).Font(MuseumFont(21, TEXT("Bold"))).ColorAndOpacity(Gold)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(4.0f)
					[
						MakeButton(TEXT("清理"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("repair_clean"))), Jade)
					]
					+ SGridPanel::Slot(1, 0).Padding(4.0f)
					[
						MakeButton(TEXT("拼合"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("repair_join"))), Gold)
					]
					+ SGridPanel::Slot(2, 0).Padding(4.0f)
					[
						MakeButton(TEXT("加固"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialAction, FString(TEXT("repair_lock"))), Cinnabar)
					]
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 20.0f, 0.0f, 0.0f))
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(4.0f)
					[
						MakeButton(TEXT("重置试炼"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleTrialReset), PanelBgLight)
					]
					+ SGridPanel::Slot(1, 0).Padding(4.0f)
					[
						MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
					]
				]
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildCompletionPanel()
{
	return SAssignNew(CompletionPanel, SBorder)
	.BorderBackgroundColor(FLinearColor(0.02f, 0.05f, 0.04f, 0.96f))
	.Padding(FMargin(26.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(660.0f)
		[
			SNew(SVerticalBox)
			+ SVerticalBox::Slot().AutoHeight()
			[
				SNew(STextBlock).Text(FText::FromString(TEXT("古蜀探索档案已完成"))).Font(MuseumFont(30, TEXT("Bold"))).ColorAndOpacity(Gold)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 10.0f, 0.0f, 0.0f))
			[
				SNew(STextBlock)
				.Text(FText::FromString(TEXT("结算说明：这里展示本次参观身份、完成度、探索称号和各模块进度。可继续参观或回到档案页保存结果。")))
				.Font(MuseumFont(16))
				.ColorAndOpacity(TextSecondary)
				.AutoWrapText(true)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
			[
				MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
			]
			+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 14.0f, 0.0f, 18.0f))
			[
				SAssignNew(CompletionText, STextBlock).Font(MuseumFont(18)).ColorAndOpacity(TextPrimary).AutoWrapText(true)
			]
			+ SVerticalBox::Slot().AutoHeight()
			[
				MakeButton(TEXT("继续参观"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::BuildArtifactPanel()
{
	return SAssignNew(ArtifactPanel, SBorder)
	.BorderBackgroundColor(FLinearColor(0.018f, 0.030f, 0.026f, 0.97f))
	.Padding(FMargin(26.0f))
	.Visibility(EVisibility::Collapsed)
	[
		SNew(SBox)
		.WidthOverride(760.0f)
		.MaxDesiredHeight(720.0f)
		[
			SNew(SScrollBox)
			+ SScrollBox::Slot()
			[
				SNew(SVerticalBox)
				+ SVerticalBox::Slot().AutoHeight()
				[
					MakePanelTitle(TEXT("文物近距检视"), TEXT("玩法说明：阅读文物关键词和文化说明，点击“收录到探索档案”即可完成打卡；该面板不修改原场景文物蓝图。"))
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 12.0f, 0.0f, 0.0f))
				[
					MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 18.0f, 0.0f, 6.0f))
				[
					SAssignNew(ArtifactTitleText, STextBlock)
					.Font(MuseumFont(28, TEXT("Bold")))
					.ColorAndOpacity(Gold)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 12.0f))
				[
					SAssignNew(ArtifactMetaText, STextBlock)
					.Font(MuseumFont(17, TEXT("Bold")))
					.ColorAndOpacity(TextSoft)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot().AutoHeight()
				[
					SAssignNew(ArtifactDetailText, STextBlock)
					.Font(MuseumFont(18))
					.ColorAndOpacity(TextPrimary)
					.AutoWrapText(true)
				]
				+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 22.0f, 0.0f, 0.0f))
				[
					SNew(SGridPanel)
					+ SGridPanel::Slot(0, 0).Padding(4.0f)
					[
						MakeButton(TEXT("收录到探索档案"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleCollectCurrentArtifact), Gold)
					]
					+ SGridPanel::Slot(1, 0).Padding(4.0f)
					[
						MakeButton(TEXT("返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
					]
				]
			]
		]
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::MakePanelTitle(const FString& Title, const FString& Subtitle) const
{
	return SNew(SVerticalBox)
	+ SVerticalBox::Slot().AutoHeight()
	[
		SNew(STextBlock).Text(FText::FromString(Title)).Font(MuseumFont(28, TEXT("Bold"))).ColorAndOpacity(Gold)
	]
	+ SVerticalBox::Slot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
	[
		SNew(STextBlock).Text(FText::FromString(Subtitle)).Font(MuseumFont(16)).ColorAndOpacity(TextSecondary).AutoWrapText(true)
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::MakeButton(const FString& Label, FOnClicked OnClicked, const FLinearColor& Color) const
{
	return SNew(SButton)
	.ButtonColorAndOpacity(Color)
	.ContentPadding(FMargin(14.0f, 10.0f))
	.OnClicked(OnClicked)
	[
		SNew(STextBlock)
		.Text(FText::FromString(Label))
		.Font(MuseumFont(16, TEXT("Bold")))
		.ColorAndOpacity(TextPrimary)
		.Justification(ETextJustify::Center)
	];
}

TSharedRef<SWidget> UMuseumExperienceWidget::MakeStampButton(const FString& StampId, const FString& Label)
{
	const bool bCollected = CollectedStamps.Contains(StampId);
	return MakeButton(bCollected ? FString::Printf(TEXT("已点亮：%s"), *Label.RightChop(3)) : Label,
		FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleCollectStamp, StampId),
		bCollected ? Gold : Jade);
}

TSharedRef<SWidget> UMuseumExperienceWidget::MakeArtifactInspectButton(const FString& ArtifactId, const FString& Label)
{
	const bool bCollected = CollectedStamps.Contains(ArtifactId);
	return MakeButton(bCollected ? FString::Printf(TEXT("检视：%s（已收录）"), *Label) : FString::Printf(TEXT("检视：%s"), *Label),
		FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleInspectArtifact, ArtifactId),
		bCollected ? Gold : PanelBgLight);
}

void UMuseumExperienceWidget::ShowStartScreen(EStartScreen Screen)
{
	CurrentStartScreen = Screen;
	if (!StartContentHost)
	{
		return;
	}

	switch (CurrentStartScreen)
	{
	case EStartScreen::Login:
		StartContentHost->SetContent(BuildLoginPage());
		break;
	case EStartScreen::About:
		StartContentHost->SetContent(BuildAboutPage());
		break;
	case EStartScreen::Settings:
		StartContentHost->SetContent(BuildSettingsPage());
		break;
	case EStartScreen::Credits:
		StartContentHost->SetContent(BuildCreditsPage());
		break;
	case EStartScreen::Main:
	default:
		StartContentHost->SetContent(BuildStartMenuPage());
		break;
	}
}

void UMuseumExperienceWidget::SetStartFeedback(const FString& Message)
{
	if (StartFeedbackText)
	{
		StartFeedbackText->SetText(FText::FromString(Message));
	}
}

void UMuseumExperienceWidget::SetInteractionPrompt(const FString& Message)
{
	if (PromptText)
	{
		PromptText->SetText(FText::FromString(Message));
	}
	if (PromptPanel)
	{
		PromptPanel->SetVisibility(Message.IsEmpty() ? EVisibility::Collapsed : EVisibility::HitTestInvisible);
	}
}

void UMuseumExperienceWidget::LoadExperience()
{
	if (!UGameplayStatics::DoesSaveGameExist(SaveSlotName, SaveUserIndex))
	{
		return;
	}

	UMuseumExperienceSaveGame* SaveGame = Cast<UMuseumExperienceSaveGame>(UGameplayStatics::LoadGameFromSlot(SaveSlotName, SaveUserIndex));
	if (SaveGame)
	{
		ApplySaveGame(SaveGame);
	}
}

void UMuseumExperienceWidget::ApplySaveGame(UMuseumExperienceSaveGame* SaveGame)
{
	if (!SaveGame)
	{
		return;
	}

	LastAccountName = SaveGame->AccountName.IsEmpty() ? TEXT("guest") : SaveGame->AccountName;
	LoadedVisitorName = SaveGame->VisitorName;
	LoadedVisitorRole = SaveGame->VisitorRole;
	CurrentGuideNarration = SaveGame->CurrentGuideNarration.IsEmpty() ? CurrentGuideNarration : SaveGame->CurrentGuideNarration;

	CollectedStamps.Reset();
	for (const FString& StampId : SaveGame->CollectedStamps)
	{
		CollectedStamps.Add(StampId);
	}

	CompletedRouteNodes.Reset();
	for (const FString& NodeId : SaveGame->CompletedRouteNodes)
	{
		CompletedRouteNodes.Add(NodeId);
	}

	TrialBadges.Reset();
	for (const FString& BadgeId : SaveGame->TrialBadges)
	{
		TrialBadges.Add(BadgeId);
	}

	AnsweredQuestions.Reset();
	for (const int32 QuestionIndex : SaveGame->AnsweredQuestions)
	{
		AnsweredQuestions.Add(QuestionIndex);
	}

	TrialRepairOrder = SaveGame->TrialRepairOrder;
	PuzzleInput = SaveGame->PuzzleInput;
	bWatchedVideo = SaveGame->bWatchedVideo;
	bPuzzleSolved = SaveGame->bPuzzleSolved;
	bTrialCompleted = SaveGame->bTrialCompleted;
	CurrentQuestionIndex = FMath::Clamp(SaveGame->CurrentQuestionIndex, 0, Questions.Num());
	QuizScore = FMath::Clamp(SaveGame->QuizScore, 0, Questions.Num());

	if (AccountTextBox)
	{
		AccountTextBox->SetText(FText::FromString(LastAccountName));
	}
	if (NameTextBox && !LoadedVisitorName.IsEmpty())
	{
		NameTextBox->SetText(FText::FromString(LoadedVisitorName));
	}
	if (RoleTextBox && !LoadedVisitorRole.IsEmpty())
	{
		RoleTextBox->SetText(FText::FromString(LoadedVisitorRole));
	}
}

UMuseumExperienceSaveGame* UMuseumExperienceWidget::BuildSaveGame() const
{
	UMuseumExperienceSaveGame* SaveGame = Cast<UMuseumExperienceSaveGame>(UGameplayStatics::CreateSaveGameObject(UMuseumExperienceSaveGame::StaticClass()));
	if (!SaveGame)
	{
		return nullptr;
	}

	SaveGame->AccountName = AccountTextBox.IsValid() ? AccountTextBox->GetText().ToString().TrimStartAndEnd() : LastAccountName;
	SaveGame->VisitorName = GetVisitorDisplayName();
	SaveGame->VisitorRole = RoleTextBox.IsValid() ? RoleTextBox->GetText().ToString().TrimStartAndEnd() : LoadedVisitorRole;
	SaveGame->CurrentGuideNarration = CurrentGuideNarration;

	for (const FString& StampId : CollectedStamps)
	{
		SaveGame->CollectedStamps.Add(StampId);
	}
	for (const FString& NodeId : CompletedRouteNodes)
	{
		SaveGame->CompletedRouteNodes.Add(NodeId);
	}
	for (const FString& BadgeId : TrialBadges)
	{
		SaveGame->TrialBadges.Add(BadgeId);
	}
	for (const int32 QuestionIndex : AnsweredQuestions)
	{
		SaveGame->AnsweredQuestions.Add(QuestionIndex);
	}

	SaveGame->TrialRepairOrder = TrialRepairOrder;
	SaveGame->PuzzleInput = PuzzleInput;
	SaveGame->bArchiveCompleted = bArchiveCompleted;
	SaveGame->bWatchedVideo = bWatchedVideo;
	SaveGame->bPuzzleSolved = bPuzzleSolved;
	SaveGame->bTrialCompleted = bTrialCompleted;
	SaveGame->CurrentQuestionIndex = CurrentQuestionIndex;
	SaveGame->QuizScore = QuizScore;
	return SaveGame;
}

void UMuseumExperienceWidget::SaveExperience()
{
	UMuseumExperienceSaveGame* SaveGame = BuildSaveGame();
	if (SaveGame)
	{
		UGameplayStatics::SaveGameToSlot(SaveGame, SaveSlotName, SaveUserIndex);
	}
}

FReply UMuseumExperienceWidget::HandleShowLogin()
{
	ShowStartScreen(EStartScreen::Login);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleShowAbout()
{
	ShowStartScreen(EStartScreen::About);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleShowSettings()
{
	ShowStartScreen(EStartScreen::Settings);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleShowCredits()
{
	ShowStartScreen(EStartScreen::Credits);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleBackToStartMenu()
{
	ShowStartScreen(EStartScreen::Main);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleEnterMuseum()
{
	const FString Account = AccountTextBox.IsValid() ? AccountTextBox->GetText().ToString().TrimStartAndEnd() : TEXT("");
	const FString Password = PasswordTextBox.IsValid() ? PasswordTextBox->GetText().ToString() : TEXT("");
	if (Account.IsEmpty() || Password.IsEmpty())
	{
		SetStartFeedback(TEXT("请输入账号和密码后再进入展馆。"));
		return FReply::Handled();
	}

	bArchiveCompleted = true;
	if (StartPanel)
	{
		StartPanel->SetVisibility(EVisibility::Collapsed);
	}
	if (HudPanel)
	{
		HudPanel->SetVisibility(EVisibility::Visible);
	}

	if (Director.IsValid())
	{
		Director->PlayWelcomeBroadcast();
		Director->NotifyWidgetEnteredMuseum();
	}

	LastAccountName = Account;
	SetStatus(FString::Printf(TEXT("%s，欢迎进入三星堆探索馆。"), *GetVisitorDisplayName()));
	SetInteractionPrompt(TEXT("入馆档案已建立。靠近展区会自动记录路线，也可以按 H 打开导览手册。"));
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleSettingPreset(FString PresetName)
{
	SetStartFeedback(PresetName);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleExitExperience()
{
	FPlatformMisc::RequestExit(false);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleOpenGuide()
{
	ShowGuidePanel(true);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleOpenQuiz()
{
	ShowQuizPanel(true);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleOpenPuzzle()
{
	ShowPuzzlePanel(true);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleOpenArchive()
{
	ShowArchivePanel(true);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleOpenTrial()
{
	ShowTrialPanel(true);
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleClosePanels()
{
	ShowGuidePanel(false);
	ShowQuizPanel(false);
	ShowPuzzlePanel(false);
	ShowArchivePanel(false);
	ShowTrialPanel(false);
	ShowCompletionPanel(false);
	ShowArtifactPanel(false);
	if (HudPanel && bArchiveCompleted)
	{
		HudPanel->SetVisibility(EVisibility::Visible);
	}
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleQuizAnswer(int32 OptionIndex)
{
	if (!Questions.IsValidIndex(CurrentQuestionIndex))
	{
		return FReply::Handled();
	}

	FMuseumQuestion& Question = Questions[CurrentQuestionIndex];
	const bool bCorrect = OptionIndex == Question.CorrectIndex;
	if (!AnsweredQuestions.Contains(CurrentQuestionIndex))
	{
		AnsweredQuestions.Add(CurrentQuestionIndex);
		QuizScore += bCorrect ? 1 : 0;
	}

	SetStatus(FString::Printf(TEXT("%s %s"), bCorrect ? TEXT("回答正确。") : TEXT("回答不对。"), *Question.Explanation));
	CurrentQuestionIndex = FMath::Clamp(CurrentQuestionIndex + 1, 0, Questions.Num());
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandlePuzzleToken(int32 TokenIndex)
{
	if (bPuzzleSolved)
	{
		return FReply::Handled();
	}

	PuzzleInput.Add(TokenIndex);
	const TArray<int32> Expected = { 0, 1, 3, 2 };

	if (PuzzleInput.Num() >= Expected.Num())
	{
		bPuzzleSolved = PuzzleInput == Expected;
		SetStatus(bPuzzleSolved ? TEXT("神纹译码完成：太阳、神鸟、神树与纵目连成了古蜀线索。") : TEXT("顺序还不对，试着按提示重新排列。"));
		if (!bPuzzleSolved)
		{
			PuzzleInput.Reset();
		}
	}

	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleResetPuzzle()
{
	PuzzleInput.Reset();
	bPuzzleSolved = false;
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleCollectStamp(FString StampId)
{
	CollectedStamps.Add(StampId);
	FString StampStory = TEXT("文物印记已记录。");
	if (StampId == TEXT("mask"))
	{
		StampStory = TEXT("青铜纵目面具：夸张的眼部和耳部让它成为三星堆最具辨识度的精神符号。");
	}
	else if (StampId == TEXT("tree"))
	{
		StampStory = TEXT("青铜神树：以树、鸟、太阳等意象连接天地，适合作为古蜀宇宙观线索。");
	}
	else if (StampId == TEXT("sun"))
	{
		StampStory = TEXT("太阳轮与神鸟：把太阳崇拜、自然观察和祭祀想象放进同一条叙事链。");
	}

	SetStatus(FString::Printf(TEXT("%s\n已点亮 %d/3 个文物印记。"), *StampStory, FMath::Min(CollectedStamps.Num(), 3)));
	SetInteractionPrompt(FString::Printf(TEXT("已收录：%s。打开档案可查看全部文物印记。"), *GetArtifactTitle(StampId)));
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleInspectArtifact(FString ArtifactId)
{
	CurrentArtifactId = ArtifactId;
	ShowArtifactPanel(true);
	RefreshArtifactPanel();
	SetInteractionPrompt(FString::Printf(TEXT("正在检视：%s。可选择收录到探索档案。"), *GetArtifactTitle(ArtifactId)));
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleCollectCurrentArtifact()
{
	CollectedStamps.Add(CurrentArtifactId);
	SetStatus(FString::Printf(TEXT("%s 已收录到探索档案。"), *GetArtifactTitle(CurrentArtifactId)));
	SetInteractionPrompt(FString::Printf(TEXT("档案更新：%s 已收录。"), *GetArtifactTitle(CurrentArtifactId)));
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleRouteNode(FString NodeId)
{
	CompletedRouteNodes.Add(NodeId);

	if (NodeId == TEXT("entry"))
	{
		CurrentGuideNarration = TEXT("数字讲解员：入口任务已确认。请沿展线先观察青铜面具，它会帮助你理解古蜀文明的视觉符号。");
	}
	else if (NodeId == TEXT("mask_zone"))
	{
		CurrentGuideNarration = TEXT("数字讲解员：面具展区已记录。纵目、阔耳和夸张比例不是写实，而是精神与身份的象征表达。");
		CollectedStamps.Add(TEXT("mask"));
	}
	else if (NodeId == TEXT("tree_zone"))
	{
		CurrentGuideNarration = TEXT("数字讲解员：神树展区已记录。神树把太阳、神鸟和天地沟通组织成了古蜀人的宇宙想象。");
		CollectedStamps.Add(TEXT("tree"));
	}
	else if (NodeId == TEXT("cinema"))
	{
		CurrentGuideNarration = TEXT("数字讲解员：影厅节点已记录。新增导览只记录参观进度，视频播放继续使用场景中原有交互，避免重复打开 MediaPlayer。");
		bWatchedVideo = true;
	}
	else if (NodeId == TEXT("finale"))
	{
		CurrentGuideNarration = TEXT("数字讲解员：终章已开启。请查看探索档案和结算结果，确认你的古蜀探索完成度。");
		ShowCompletionPanel(true);
	}

	if (GuideNarrationText)
	{
		GuideNarrationText->SetText(FText::FromString(CurrentGuideNarration));
	}
	SetStatus(CurrentGuideNarration);
	SetInteractionPrompt(CurrentGuideNarration);
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleTrialAction(FString ActionId)
{
	if (ActionId == TEXT("dig_b"))
	{
		TrialBadges.Add(TEXT("dig"));
		CurrentGuideNarration = TEXT("数字讲解员：考古探方完成。灰坑边缘最适合观察堆积关系，能够帮助判断遗存形成过程。");
	}
	else if (ActionId.StartsWith(TEXT("dig_")))
	{
		CurrentGuideNarration = TEXT("数字讲解员：这个区域信息价值较低。考古记录需要优先选择能说明地层关系的位置。");
	}
	else if (ActionId == TEXT("ritual_sun"))
	{
		TrialBadges.Add(TEXT("ritual_sun"));
		CurrentGuideNarration = TEXT("数字讲解员：太阳符号已点亮，下一步寻找神鸟意象。");
	}
	else if (ActionId == TEXT("ritual_bird") && TrialBadges.Contains(TEXT("ritual_sun")))
	{
		TrialBadges.Add(TEXT("ritual_bird"));
		CurrentGuideNarration = TEXT("数字讲解员：神鸟符号已点亮，它连接太阳崇拜与天空想象。");
	}
	else if (ActionId == TEXT("ritual_tree") && TrialBadges.Contains(TEXT("ritual_sun")) && TrialBadges.Contains(TEXT("ritual_bird")))
	{
		TrialBadges.Add(TEXT("ritual"));
		CollectedStamps.Add(TEXT("sun"));
		CurrentGuideNarration = TEXT("数字讲解员：神树祭仪完成。日、鸟、树组成了古蜀人理解天地的符号链。");
	}
	else if (ActionId.StartsWith(TEXT("ritual_")))
	{
		CurrentGuideNarration = TEXT("数字讲解员：祭仪顺序不完整。请先点亮太阳，再点神鸟，最后点神树。");
	}
	else if (ActionId.StartsWith(TEXT("repair_")))
	{
		TrialRepairOrder.Add(ActionId);
		const TArray<FString> Expected = { TEXT("repair_clean"), TEXT("repair_join"), TEXT("repair_lock") };
		if (TrialRepairOrder.Num() >= Expected.Num())
		{
			if (TrialRepairOrder == Expected)
			{
				TrialBadges.Add(TEXT("repair"));
				CurrentGuideNarration = TEXT("数字讲解员：青铜修复完成。清理、拼合、加固的顺序保证了文物信息不被二次破坏。");
			}
			else
			{
				CurrentGuideNarration = TEXT("数字讲解员：修复顺序有误，已退回修复台。正确顺序是清理、拼合、加固。");
				TrialRepairOrder.Reset();
			}
		}
		else
		{
			CurrentGuideNarration = TEXT("数字讲解员：修复步骤已记录，请继续完成三步流程。");
		}
	}

	bTrialCompleted = TrialBadges.Contains(TEXT("dig")) && TrialBadges.Contains(TEXT("ritual")) && TrialBadges.Contains(TEXT("repair"));
	if (bTrialCompleted)
	{
		CompletedRouteNodes.Add(TEXT("finale"));
		CurrentGuideNarration = TEXT("数字讲解员：古蜀互动剧场全部完成，试炼徽章已写入探索档案。现在可以查看终章结算。");
	}

	if (TrialText)
	{
		TrialText->SetText(FText::FromString(GetTrialText()));
	}
	SetStatus(CurrentGuideNarration);
	SetInteractionPrompt(CurrentGuideNarration);
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleTrialReset()
{
	TrialBadges.Reset();
	TrialRepairOrder.Reset();
	bTrialCompleted = false;
	CurrentGuideNarration = TEXT("数字讲解员：互动剧场已重置，请重新完成三个小游戏节点。");
	if (TrialText)
	{
		TrialText->SetText(FText::FromString(GetTrialText()));
	}
	SaveExperience();
	RefreshAll();
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleSaveArchive()
{
	SaveExperience();
	SetStatus(TEXT("探索档案已保存到本地，下次进入可继续当前进度。"));
	SetInteractionPrompt(TEXT("本地档案已保存。"));
	return FReply::Handled();
}

FReply UMuseumExperienceWidget::HandleResetArchiveSave()
{
	UGameplayStatics::DeleteGameInSlot(SaveSlotName, SaveUserIndex);
	CollectedStamps.Reset();
	CompletedRouteNodes.Reset();
	TrialBadges.Reset();
	TrialRepairOrder.Reset();
	AnsweredQuestions.Reset();
	PuzzleInput.Reset();
	bWatchedVideo = false;
	bPuzzleSolved = false;
	bTrialCompleted = false;
	CurrentQuestionIndex = 0;
	QuizScore = 0;
	CurrentGuideNarration = TEXT("数字讲解员：本地档案已清空。你可以重新开始一次探索记录。");
	SetStatus(CurrentGuideNarration);
	SetInteractionPrompt(TEXT("本地档案已清空。"));
	RefreshAll();
	return FReply::Handled();
}

void UMuseumExperienceWidget::NotifyWorldStation(const FString& StationId)
{
	if (StationId == TEXT("trial"))
	{
		CompletedRouteNodes.Add(TEXT("finale"));
		CurrentGuideNarration = TEXT("数字讲解员：你进入了古蜀互动剧场。完成三个小游戏后，试炼徽章会写入探索档案。");
		SetStatus(CurrentGuideNarration);
		SetInteractionPrompt(TEXT("发现互动节点：古蜀互动剧场。完成三个小游戏可提高最终完成度。"));
		ShowTrialPanel(true);
		SaveExperience();
		RefreshAll();
		return;
	}
	if (StationId == TEXT("archive"))
	{
		CurrentGuideNarration = TEXT("数字讲解员：探索档案台已打开。这里会汇总你的参观路线、文物印记和小游戏成果。");
		SetStatus(CurrentGuideNarration);
		SetInteractionPrompt(TEXT("发现互动节点：探索档案台。可保存、查看或结算本次探索。"));
		ShowArchivePanel(true);
		SaveExperience();
		RefreshAll();
		return;
	}

	HandleRouteNode(StationId);
}

void UMuseumExperienceWidget::ToggleGuidePanel()
{
	const bool bVisible = GuidePanel && GuidePanel->GetVisibility() == EVisibility::Visible;
	ShowGuidePanel(!bVisible);
}

void UMuseumExperienceWidget::ToggleQuizPanel()
{
	const bool bVisible = QuizPanel && QuizPanel->GetVisibility() == EVisibility::Visible;
	ShowQuizPanel(!bVisible);
}

void UMuseumExperienceWidget::ShowGuidePanel(bool bShow)
{
	if (GuidePanel)
	{
		GuidePanel->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	}
	if (bShow)
	{
		if (HudPanel)
		{
			HudPanel->SetVisibility(EVisibility::Collapsed);
		}
		ShowQuizPanel(false);
		ShowPuzzlePanel(false);
		ShowArchivePanel(false);
		ShowTrialPanel(false);
		ShowCompletionPanel(false);
		ShowArtifactPanel(false);
	}
}

void UMuseumExperienceWidget::ShowQuizPanel(bool bShow)
{
	if (QuizPanel)
	{
		QuizPanel->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	}
	if (bShow)
	{
		if (HudPanel)
		{
			HudPanel->SetVisibility(EVisibility::Collapsed);
		}
		ShowGuidePanel(false);
		ShowPuzzlePanel(false);
		ShowArchivePanel(false);
		ShowTrialPanel(false);
		ShowCompletionPanel(false);
		ShowArtifactPanel(false);
	}
}

void UMuseumExperienceWidget::ShowPuzzlePanel(bool bShow)
{
	if (PuzzlePanel)
	{
		PuzzlePanel->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	}
	if (bShow)
	{
		if (HudPanel)
		{
			HudPanel->SetVisibility(EVisibility::Collapsed);
		}
		ShowGuidePanel(false);
		ShowQuizPanel(false);
		ShowArchivePanel(false);
		ShowTrialPanel(false);
		ShowCompletionPanel(false);
		ShowArtifactPanel(false);
	}
}

void UMuseumExperienceWidget::ShowArchivePanel(bool bShow)
{
	if (ArchivePanel)
	{
		ArchivePanel->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	}
	if (ArchiveText)
	{
		ArchiveText->SetText(FText::FromString(GetArtifactArchiveText()));
	}
	if (bShow)
	{
		if (HudPanel)
		{
			HudPanel->SetVisibility(EVisibility::Collapsed);
		}
		ShowGuidePanel(false);
		ShowQuizPanel(false);
		ShowPuzzlePanel(false);
		ShowTrialPanel(false);
		ShowCompletionPanel(false);
		ShowArtifactPanel(false);
	}
}

void UMuseumExperienceWidget::ShowTrialPanel(bool bShow)
{
	if (TrialPanel)
	{
		TrialPanel->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	}
	if (TrialText)
	{
		TrialText->SetText(FText::FromString(GetTrialText()));
	}
	if (bShow)
	{
		if (HudPanel)
		{
			HudPanel->SetVisibility(EVisibility::Collapsed);
		}
		ShowGuidePanel(false);
		ShowQuizPanel(false);
		ShowPuzzlePanel(false);
		ShowArchivePanel(false);
		ShowCompletionPanel(false);
		ShowArtifactPanel(false);
	}
}

void UMuseumExperienceWidget::ShowCompletionPanel(bool bShow)
{
	if (CompletionPanel)
	{
		CompletionPanel->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	}
	if (bShow)
	{
		if (HudPanel)
		{
			HudPanel->SetVisibility(EVisibility::Collapsed);
		}
		ShowGuidePanel(false);
		ShowQuizPanel(false);
		ShowPuzzlePanel(false);
		ShowArchivePanel(false);
		ShowTrialPanel(false);
		ShowArtifactPanel(false);
	}
}

void UMuseumExperienceWidget::ShowArtifactPanel(bool bShow)
{
	if (ArtifactPanel)
	{
		ArtifactPanel->SetVisibility(bShow ? EVisibility::Visible : EVisibility::Collapsed);
	}
	RefreshArtifactPanel();
	if (bShow)
	{
		if (HudPanel)
		{
			HudPanel->SetVisibility(EVisibility::Collapsed);
		}
		ShowGuidePanel(false);
		ShowQuizPanel(false);
		ShowPuzzlePanel(false);
		ShowArchivePanel(false);
		ShowTrialPanel(false);
		ShowCompletionPanel(false);
	}
}

void UMuseumExperienceWidget::RefreshAll()
{
	RefreshGoals();
	RefreshVideoTitle();
	RefreshQuiz();
	RefreshPuzzle();
	RefreshArtifactPanel();
	if (GuideNarrationText)
	{
		GuideNarrationText->SetText(FText::FromString(CurrentGuideNarration));
	}
	if (ArchiveText)
	{
		ArchiveText->SetText(FText::FromString(GetArtifactArchiveText()));
	}
	if (TrialText)
	{
		TrialText->SetText(FText::FromString(GetTrialText()));
	}

	if (HudPanel)
	{
		const bool bAnyPanelOpen =
			(GuidePanel && GuidePanel->GetVisibility() == EVisibility::Visible)
			|| (QuizPanel && QuizPanel->GetVisibility() == EVisibility::Visible)
			|| (PuzzlePanel && PuzzlePanel->GetVisibility() == EVisibility::Visible)
			|| (ArchivePanel && ArchivePanel->GetVisibility() == EVisibility::Visible)
			|| (TrialPanel && TrialPanel->GetVisibility() == EVisibility::Visible)
			|| (CompletionPanel && CompletionPanel->GetVisibility() == EVisibility::Visible)
			|| (ArtifactPanel && ArtifactPanel->GetVisibility() == EVisibility::Visible);
		HudPanel->SetVisibility((bArchiveCompleted && !bAnyPanelOpen) ? EVisibility::Visible : EVisibility::Collapsed);
	}

	if (CompletionText)
	{
		const FString Role = RoleTextBox.IsValid() ? RoleTextBox->GetText().ToString() : TEXT("探索者");
		const int32 Score = GetCompletionScore();
		const FString Rank = Score >= 90 ? TEXT("古蜀文明研究员") : (Score >= 70 ? TEXT("青铜文明调查员") : TEXT("入门探索者"));
		CompletionText->SetText(FText::FromString(FString::Printf(TEXT("%s / %s\n完成度：%d%%\n探索称号：%s\n问答得分：%d/%d\n参观路线：%d/5\n文物印记：%d/3\n互动试炼：%d/3\n\n%s"),
			*GetVisitorDisplayName(),
			*Role,
			Score,
			*Rank,
			QuizScore,
			Questions.Num(),
			FMath::Min(CompletedRouteNodes.Num(), 5),
			FMath::Min(CollectedStamps.Num(), 3),
			(TrialBadges.Contains(TEXT("dig")) ? 1 : 0) + (TrialBadges.Contains(TEXT("ritual")) ? 1 : 0) + (TrialBadges.Contains(TEXT("repair")) ? 1 : 0),
			*GetArtifactArchiveText())));
	}

	if (GetCompletedGoalCount() >= 5)
	{
		ShowCompletionPanel(true);
	}
}

void UMuseumExperienceWidget::RefreshGoals()
{
	if (!GoalText)
	{
		return;
	}

	const bool bQuizCompleted = QuizScore >= 3 || AnsweredQuestions.Num() >= Questions.Num();
	const bool bStampCompleted = CollectedStamps.Num() >= 3;
		const FString Text = FString::Printf(TEXT("%d/5 核心目标  |  完成度 %d%%\n路线进度：%d/5\n%s 入园档案\n%s 影厅节点记录\n%s 问答挑战\n%s 文物打卡  %d/3\n%s 神纹译码"),
		GetCompletedGoalCount(),
		GetCompletionScore(),
		FMath::Min(CompletedRouteNodes.Num(), 5),
		bArchiveCompleted ? TEXT("[x]") : TEXT("[ ]"),
		bWatchedVideo ? TEXT("[x]") : TEXT("[ ]"),
		bQuizCompleted ? TEXT("[x]") : TEXT("[ ]"),
		bStampCompleted ? TEXT("[x]") : TEXT("[ ]"),
		FMath::Min(CollectedStamps.Num(), 3),
		bPuzzleSolved ? TEXT("[x]") : TEXT("[ ]"));

	GoalText->SetText(FText::FromString(Text));
}

void UMuseumExperienceWidget::RefreshVideoTitle()
{
	if (!VideoTitleText)
	{
		return;
	}

	if (Director.IsValid())
	{
			VideoTitleText->SetText(FText::FromString(FString::Printf(TEXT("影厅影片：%s\n播放：保留原项目交互"),
				*Director->GetCurrentVideoTitle())));
	}
	else
	{
		VideoTitleText->SetText(FText::FromString(TEXT("影厅影片：等待初始化")));
	}
}

void UMuseumExperienceWidget::RefreshQuiz()
{
	if (!QuizQuestionText || !QuizOptionsBox || !QuizProgressText)
	{
		return;
	}

	QuizOptionsBox->ClearChildren();
	QuizProgressText->SetText(FText::FromString(FString::Printf(TEXT("进度 %d/%d    得分 %d"), AnsweredQuestions.Num(), Questions.Num(), QuizScore)));

	if (!Questions.IsValidIndex(CurrentQuestionIndex))
	{
		QuizQuestionText->SetText(FText::FromString(FString::Printf(TEXT("问答完成，最终得分 %d/%d。"), QuizScore, Questions.Num())));
		QuizOptionsBox->AddSlot().AutoHeight()
		[
			MakeButton(TEXT("关闭并返回展馆"), FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleClosePanels), Jade)
		];
		return;
	}

	const FMuseumQuestion& Question = Questions[CurrentQuestionIndex];
	QuizQuestionText->SetText(FText::FromString(Question.Question));
	for (int32 Index = 0; Index < Question.Options.Num(); ++Index)
	{
		QuizOptionsBox->AddSlot().AutoHeight().Padding(FMargin(0.0f, 6.0f, 0.0f, 0.0f))
		[
			MakeButton(Question.Options[Index], FOnClicked::CreateUObject(this, &UMuseumExperienceWidget::HandleQuizAnswer, Index), PanelBgLight)
		];
	}
}

void UMuseumExperienceWidget::RefreshPuzzle()
{
	if (!PuzzleProgressText)
	{
		return;
	}

	const TArray<FString> Tokens = { TEXT("日"), TEXT("鸟"), TEXT("目"), TEXT("树") };
	FString InputText;
	for (int32 TokenIndex : PuzzleInput)
	{
		if (Tokens.IsValidIndex(TokenIndex))
		{
			InputText += Tokens[TokenIndex] + TEXT(" ");
		}
	}

	if (bPuzzleSolved)
	{
		PuzzleProgressText->SetText(FText::FromString(TEXT("已解开：日 -> 鸟 -> 树 -> 目。古蜀符号链已点亮。")));
	}
	else
	{
		PuzzleProgressText->SetText(FText::FromString(FString::Printf(TEXT("当前输入：%s\n目标顺序需要把四个意象连成一句完整的古蜀线索。"), *InputText)));
	}
}

void UMuseumExperienceWidget::RefreshArtifactPanel()
{
	if (ArtifactTitleText)
	{
		ArtifactTitleText->SetText(FText::FromString(GetArtifactTitle(CurrentArtifactId)));
	}
	if (ArtifactMetaText)
	{
		ArtifactMetaText->SetText(FText::FromString(GetArtifactMeta(CurrentArtifactId)));
	}
	if (ArtifactDetailText)
	{
		const FString CollectedText = CollectedStamps.Contains(CurrentArtifactId)
			? TEXT("\n\n档案状态：已收录。")
			: TEXT("\n\n档案状态：未收录。点击下方按钮可写入探索档案。");
		ArtifactDetailText->SetText(FText::FromString(GetArtifactDetail(CurrentArtifactId) + CollectedText));
	}
}

void UMuseumExperienceWidget::SetStatus(const FString& Message)
{
	if (StatusText)
	{
		StatusText->SetText(FText::FromString(Message));
	}
}

int32 UMuseumExperienceWidget::GetCompletedGoalCount() const
{
	const bool bQuizCompleted = QuizScore >= 3 || AnsweredQuestions.Num() >= Questions.Num();
	const bool bStampCompleted = CollectedStamps.Num() >= 3;

	return (bArchiveCompleted ? 1 : 0)
		+ (bWatchedVideo ? 1 : 0)
		+ (bQuizCompleted ? 1 : 0)
		+ (bStampCompleted ? 1 : 0)
		+ (bPuzzleSolved ? 1 : 0);
}

int32 UMuseumExperienceWidget::GetCompletionScore() const
{
	int32 Score = 0;
	Score += bArchiveCompleted ? 10 : 0;
	Score += FMath::Min(CompletedRouteNodes.Num(), 5) * 6;
	Score += bWatchedVideo ? 10 : 0;
	Score += FMath::Min(CollectedStamps.Num(), 3) * 8;
	Score += Questions.Num() > 0 ? FMath::RoundToInt((static_cast<float>(QuizScore) / static_cast<float>(Questions.Num())) * 15.0f) : 0;
	Score += bPuzzleSolved ? 6 : 0;
	Score += bTrialCompleted ? 10 : ((TrialBadges.Contains(TEXT("dig")) ? 3 : 0) + (TrialBadges.Contains(TEXT("ritual")) ? 3 : 0) + (TrialBadges.Contains(TEXT("repair")) ? 3 : 0));
	return FMath::Clamp(Score, 0, 100);
}

FString UMuseumExperienceWidget::GetVisitorDisplayName() const
{
	if (NameTextBox.IsValid())
	{
		const FString Name = NameTextBox->GetText().ToString().TrimStartAndEnd();
		if (!Name.IsEmpty())
		{
			return Name;
		}
	}

	return TEXT("古蜀访客");
}

FString UMuseumExperienceWidget::GetRouteText() const
{
	return FString::Printf(TEXT("%s 入口大厅：领取探索任务\n%s 面具展区：观察纵目符号\n%s 神树展区：理解天地想象\n%s 影厅：记录考古背景\n%s 终章：完成知识回收"),
		CompletedRouteNodes.Contains(TEXT("entry")) ? TEXT("[x]") : TEXT("[ ]"),
		CompletedRouteNodes.Contains(TEXT("mask_zone")) ? TEXT("[x]") : TEXT("[ ]"),
		CompletedRouteNodes.Contains(TEXT("tree_zone")) ? TEXT("[x]") : TEXT("[ ]"),
		CompletedRouteNodes.Contains(TEXT("cinema")) ? TEXT("[x]") : TEXT("[ ]"),
		CompletedRouteNodes.Contains(TEXT("finale")) ? TEXT("[x]") : TEXT("[ ]"));
}

FString UMuseumExperienceWidget::GetArtifactArchiveText() const
{
	const FString MaskLine = CollectedStamps.Contains(TEXT("mask"))
		? TEXT("[x] 青铜纵目面具：已记录。关键词：纵目、阔耳、精神象征。")
		: TEXT("[ ] 青铜纵目面具：未记录。建议在导览手册中点亮。");
	const FString TreeLine = CollectedStamps.Contains(TEXT("tree"))
		? TEXT("[x] 青铜神树：已记录。关键词：天地沟通、太阳、神鸟。")
		: TEXT("[ ] 青铜神树：未记录。建议完成神树展区路线。");
	const FString SunLine = CollectedStamps.Contains(TEXT("sun"))
		? TEXT("[x] 太阳轮与神鸟：已记录。关键词：太阳崇拜、自然观察、祭祀意象。")
		: TEXT("[ ] 太阳轮与神鸟：未记录。建议在文物打卡中点亮。");

	return FString::Printf(TEXT("参观者：%s\n完成度：%d%%\n\n参观路线\n%s\n\n文物印记\n%s\n%s\n%s\n\n影厅记录\n%s 原项目影片：%s\n\n问答记录\n得分：%d/%d\n\n小游戏记录\n%s 神纹译码"),
		*GetVisitorDisplayName(),
		GetCompletionScore(),
		*GetRouteText(),
		*MaskLine,
		*TreeLine,
		*SunLine,
		bWatchedVideo ? TEXT("[x]") : TEXT("[ ]"),
		Director.IsValid() ? *Director->GetCurrentVideoTitle() : TEXT("等待初始化"),
		QuizScore,
		Questions.Num(),
		bPuzzleSolved ? TEXT("[x]") : TEXT("[ ]"))
		+ FString::Printf(TEXT("\n%s 古蜀互动剧场\n%s"),
			bTrialCompleted ? TEXT("[x]") : TEXT("[ ]"),
			*GetTrialText());
}

FString UMuseumExperienceWidget::GetArtifactTitle(const FString& ArtifactId) const
{
	if (ArtifactId == TEXT("tree"))
	{
		return TEXT("青铜神树");
	}
	if (ArtifactId == TEXT("sun"))
	{
		return TEXT("太阳轮与神鸟");
	}
	return TEXT("青铜纵目面具");
}

FString UMuseumExperienceWidget::GetArtifactMeta(const FString& ArtifactId) const
{
	if (ArtifactId == TEXT("tree"))
	{
		return TEXT("观察关键词：神树 / 神鸟 / 太阳意象 / 天地沟通");
	}
	if (ArtifactId == TEXT("sun"))
	{
		return TEXT("观察关键词：太阳崇拜 / 鸟形符号 / 祭祀想象 / 自然观察");
	}
	return TEXT("观察关键词：纵目 / 阔耳 / 青铜铸造 / 身份象征");
}

FString UMuseumExperienceWidget::GetArtifactDetail(const FString& ArtifactId) const
{
	if (ArtifactId == TEXT("tree"))
	{
		return TEXT("青铜神树把树、鸟、太阳等意象组织在同一个造型系统中。它不是普通植物的写实再现，而更像古蜀人理解天地关系、太阳运行和祭祀秩序的视觉模型。检视时可以重点观察枝干层级、鸟形符号和向上生长的结构感。");
	}
	if (ArtifactId == TEXT("sun"))
	{
		return TEXT("太阳轮与神鸟构成了三星堆叙事中非常适合数字化表达的符号组合。太阳意象连接自然观察，神鸟意象连接天空与祭祀想象。把它们放进互动任务中，可以帮助参观者把单件文物理解为一组文化符号。");
	}
	return TEXT("青铜纵目面具以夸张的眼部、宽阔的耳部和强烈的面部轮廓形成独特视觉记忆。它不追求普通人脸的写实比例，而强调精神性、权力感与身份象征，是三星堆展陈中最容易被观众记住的核心符号之一。");
}

FString UMuseumExperienceWidget::GetTrialText() const
{
	const FString DigLine = TrialBadges.Contains(TEXT("dig"))
		? TEXT("[x] 考古探方：已完成。你选择了能说明堆积关系的灰坑边缘。")
		: TEXT("[ ] 考古探方：未完成。请找出最有记录价值的区域。");
	const FString RitualLine = TrialBadges.Contains(TEXT("ritual"))
		? TEXT("[x] 神树祭仪：已完成。日、鸟、树符号链已点亮。")
		: TEXT("[ ] 神树祭仪：未完成。正确顺序是日、鸟、树。");
	const FString RepairLine = TrialBadges.Contains(TEXT("repair"))
		? TEXT("[x] 青铜修复：已完成。清理、拼合、加固流程正确。")
		: TEXT("[ ] 青铜修复：未完成。当前修复步骤数：") + FString::FromInt(TrialRepairOrder.Num()) + TEXT("/3。");

	const int32 BadgeCount = (TrialBadges.Contains(TEXT("dig")) ? 1 : 0) + (TrialBadges.Contains(TEXT("ritual")) ? 1 : 0) + (TrialBadges.Contains(TEXT("repair")) ? 1 : 0);
	return FString::Printf(TEXT("互动剧场进度：%d/3\n%s\n%s\n%s\n\n完成全部试炼后会写入探索档案，并在终章结算中获得额外完成度。"),
		BadgeCount,
		*DigLine,
		*RitualLine,
		*RepairLine);
}
