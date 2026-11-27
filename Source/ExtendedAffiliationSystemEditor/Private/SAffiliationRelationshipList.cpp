// Copyright Elmarath Studio 2026 All Rights Reserved.

#include "SAffiliationRelationshipList.h"

#include "AssetRegistry/IAssetRegistry.h"
#include "Data/AffiliationDeciderBetweenGroups.h"
#include "Data/AffiliationGroupData.h"
#include "DetailLayoutBuilder.h"
#include "Editor.h"
#include "Styling/AppStyle.h"
#include "Styling/StyleColors.h"
#include "Subsystems/AssetEditorSubsystem.h"
#include "UObject/Script.h"
#include "UObject/UObjectGlobals.h"
#include "Widgets/Images/SImage.h"
#include "Widgets/Input/SHyperlink.h"
#include "Widgets/Layout/SBox.h"
#include "Widgets/Layout/SGridPanel.h"
#include "Widgets/SBoxPanel.h"
#include "Widgets/Text/STextBlock.h"

#define LOCTEXT_NAMESPACE "SAffiliationRelationshipList"

namespace AffiliationRelationshipList
{
	const FMargin CellPadding(0.f, 2.f, 16.f, 2.f);

	/** Asks From, exactly as gameplay does. */
	ETeamAttitude::Type GetAttitude(const UAffiliationGroupData& From, const UAffiliationGroupData& Towards)
	{
		// Lets Blueprint deciders run in the editor.
		FEditorScriptExecutionGuard ScriptGuard;
		return From.GetAffiliationAttitudeTowardsGroup(&Towards);
	}

	/** Every group asset in the project, OpenGroup included: highest preview priority first, then by name. Loads the assets. */
	TArray<UAffiliationGroupData*> LoadGroups(UAffiliationGroupData& OpenGroup)
	{
		TArray<FAssetData> Assets;
		IAssetRegistry::GetChecked().GetAssetsByClass(UAffiliationGroupData::StaticClass()->GetClassPathName(), Assets, true);

		TArray<UAffiliationGroupData*> Groups = { &OpenGroup };
		for (const FAssetData& Asset : Assets)
		{
			if (UAffiliationGroupData* Group = Cast<UAffiliationGroupData>(Asset.GetAsset()))
			{
				Groups.AddUnique(Group);
			}
		}

		Groups.Sort([](const UAffiliationGroupData& A, const UAffiliationGroupData& B)
		{
			return A.PreviewPriority != B.PreviewPriority
				? A.PreviewPriority > B.PreviewPriority
				: A.GetFName().LexicalLess(B.GetFName());
		});
		return Groups;
	}

	TSharedRef<SWidget> MakeHeaderCell(const FText& Text)
	{
		return SNew(STextBlock)
			.Text(Text)
			.Font(IDetailLayoutBuilder::GetDetailFontBold());
	}

	/** Swatch in the group's debug color, then its name: a link that opens it, except for the open group. */
	TSharedRef<SWidget> MakeGroupCell(UAffiliationGroupData& Group, bool bIsSubject)
	{
		const FLinearColor SwatchColor(Group.DebugColor);

		TSharedRef<SWidget> NameWidget = SNullWidget::NullWidget;
		if (bIsSubject)
		{
			NameWidget = SNew(STextBlock)
				.Text(LOCTEXT("ThisGroup", "This group"))
				.ToolTipText(LOCTEXT("ThisGroupTooltip", "How members of this group see each other."))
				.Font(IDetailLayoutBuilder::GetDetailFont());
		}
		else
		{
			const TWeakObjectPtr<UAffiliationGroupData> WeakGroup = &Group;
			NameWidget = SNew(SHyperlink)
				.Text(FText::FromString(Group.GetName()))
				.ToolTipText(FText::Format(LOCTEXT("OpenGroupTooltip", "Open {0}"), FText::FromString(Group.GetPathName())))
				.OnNavigate_Lambda([WeakGroup]()
				{
					if (UAffiliationGroupData* Target = WeakGroup.Get())
					{
						GEditor->GetEditorSubsystem<UAssetEditorSubsystem>()->OpenEditorForAsset(Target);
					}
				});
		}

		return SNew(SHorizontalBox)
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			.Padding(0.f, 0.f, 6.f, 0.f)
			[
				SNew(SBox)
				.WidthOverride(10.f)
				.HeightOverride(10.f)
				[
					SNew(SImage)
					.Image(FAppStyle::GetBrush("WhiteBrush"))
					.ColorAndOpacity(SwatchColor)
				]
			]
			+ SHorizontalBox::Slot()
			.AutoWidth()
			.VAlign(VAlign_Center)
			[
				NameWidget
			];
	}

	/** From's attitude towards Towards, colored, with the decider that produced it in the tooltip. */
	TSharedRef<SWidget> MakeAttitudeCell(const UAffiliationGroupData& From, const UAffiliationGroupData& Towards,
		ETeamAttitude::Type Attitude)
	{
		FText Label = LOCTEXT("Neutral", "Neutral");
		FSlateColor Color = FSlateColor::UseForeground();
		if (Attitude == ETeamAttitude::Friendly)
		{
			Label = LOCTEXT("Friendly", "Friendly");
			Color = FStyleColors::AccentGreen;
		}
		else if (Attitude == ETeamAttitude::Hostile)
		{
			Label = LOCTEXT("Hostile", "Hostile");
			Color = FStyleColors::AccentRed;
		}

		// Same order as GetAffiliationAttitudeTowardsGroup: a universal decider on the other group takes over.
		const bool bTakenOver = &From != &Towards && Cast<UAffiliationDecider_Universal>(Towards.AffiliationDecider) != nullptr;
		const UAffiliationGroupData& Owner = bTakenOver ? Towards : From;

		FText ToolTip;
		if (bTakenOver && Cast<UAffiliationDecider_Universal>(From.AffiliationDecider) != nullptr)
		{
			ToolTip = FText::Format(LOCTEXT("BothUniversal", "{0} and {1} are both universal, so the friendlier attitude wins."),
				FText::FromString(From.GetName()), FText::FromString(Towards.GetName()));
		}
		else if (const UAffiliationDeciderTowardsGroup* Decider = Owner.AffiliationDecider)
		{
			ToolTip = FText::Format(LOCTEXT("DecidedBy", "Decided by \"{0}\" on {1}"),
				Decider->GetClass()->GetDisplayNameText(), FText::FromString(Owner.GetName()));
		}
		else
		{
			Label = LOCTEXT("NoDecider", "Neutral (no decider)");
			ToolTip = FText::Format(LOCTEXT("NoDeciderTooltip", "{0} has no decider, so it is neutral towards everyone."),
				FText::FromString(From.GetName()));
		}

		return SNew(STextBlock)
			.Text(Label)
			.ToolTipText(ToolTip)
			.ColorAndOpacity(Color)
			.Font(IDetailLayoutBuilder::GetDetailFontBold());
	}
}

void SAffiliationRelationshipList::Construct(const FArguments& InArgs, UAffiliationGroupData* InSubject)
{
	Subject = InSubject;

	FCoreUObjectDelegates::OnObjectPropertyChanged.AddSP(this, &SAffiliationRelationshipList::HandleObjectPropertyChanged);

	IAssetRegistry& AssetRegistry = IAssetRegistry::GetChecked();
	AssetRegistry.OnAssetAdded().AddSP(this, &SAffiliationRelationshipList::HandleAssetAddedOrRemoved);
	AssetRegistry.OnAssetRemoved().AddSP(this, &SAffiliationRelationshipList::HandleAssetAddedOrRemoved);
	AssetRegistry.OnAssetRenamed().AddSP(this, &SAffiliationRelationshipList::HandleAssetRenamed);

	// A recompiled Blueprint decider can answer differently.
	GEditor->OnBlueprintCompiled().AddSP(this, &SAffiliationRelationshipList::RequestRebuild);

	RequestRebuild();
}

void SAffiliationRelationshipList::RequestRebuild()
{
	// Deferred, because the notifications can arrive during a load or compile, when a Blueprint decider must not run.
	if (!bRebuildPending)
	{
		bRebuildPending = true;
		RegisterActiveTimer(0.f, FWidgetActiveTimerDelegate::CreateSP(this, &SAffiliationRelationshipList::HandleRebuildTimer));
	}
}

EActiveTimerReturnType SAffiliationRelationshipList::HandleRebuildTimer(double CurrentTime, float DeltaTime)
{
	bRebuildPending = false;
	Rebuild();
	return EActiveTimerReturnType::Stop;
}

void SAffiliationRelationshipList::Rebuild()
{
	using namespace AffiliationRelationshipList;

	UAffiliationGroupData* SubjectGroup = Subject.Get();
	if (!SubjectGroup)
	{
		ChildSlot[SNullWidget::NullWidget];
		return;
	}

	const TSharedRef<SGridPanel> Grid = SNew(SGridPanel);
	Grid->AddSlot(0, 0).Padding(CellPadding)[MakeHeaderCell(LOCTEXT("GroupHeader", "Group"))];
	Grid->AddSlot(1, 0).Padding(CellPadding)[MakeHeaderCell(LOCTEXT("TowardsOtherHeader", "This -> Other"))];
	Grid->AddSlot(2, 0).Padding(CellPadding)[MakeHeaderCell(LOCTEXT("TowardsThisHeader", "Other -> This"))];

	// One row per group asset. The open group sits where its own priority puts it.
	const TArray<UAffiliationGroupData*> Groups = LoadGroups(*SubjectGroup);

	for (int32 Index = 0; Index < Groups.Num(); ++Index)
	{
		UAffiliationGroupData& Other = *Groups[Index];
		const int32 Row = Index + 1;

		const ETeamAttitude::Type TowardsOther = GetAttitude(*SubjectGroup, Other);
		const ETeamAttitude::Type TowardsThis = GetAttitude(Other, *SubjectGroup);

		Grid->AddSlot(0, Row).Padding(CellPadding)[MakeGroupCell(Other, &Other == SubjectGroup)];
		Grid->AddSlot(1, Row).Padding(CellPadding).VAlign(VAlign_Center)[MakeAttitudeCell(*SubjectGroup, Other, TowardsOther)];
		Grid->AddSlot(2, Row).Padding(CellPadding).VAlign(VAlign_Center)[MakeAttitudeCell(Other, *SubjectGroup, TowardsThis)];

		if (TowardsOther != TowardsThis)
		{
			Grid->AddSlot(3, Row).Padding(CellPadding).VAlign(VAlign_Center)
			[
				SNew(STextBlock)
				.Text(LOCTEXT("OneSided", "One-sided"))
				.ToolTipText(LOCTEXT("OneSidedTooltip", "The two groups do not see each other the same way."))
				.ColorAndOpacity(FStyleColors::Warning)
				.Font(IDetailLayoutBuilder::GetDetailFont())
			];
		}
	}

	ChildSlot
	.Padding(0.f, 4.f)
	[
		Grid
	];
}

void SAffiliationRelationshipList::HandleObjectPropertyChanged(UObject* Object, FPropertyChangedEvent& PropertyChangedEvent)
{
	// Any group asset, or anything instanced inside one (its decider or metadata), can change a result.
	if (Object && (Object->IsA<UAffiliationGroupData>() || Object->GetTypedOuter<UAffiliationGroupData>()))
	{
		RequestRebuild();
	}
}

void SAffiliationRelationshipList::HandleAssetAddedOrRemoved(const FAssetData& AssetData)
{
	if (AssetData.IsInstanceOf(UAffiliationGroupData::StaticClass()))
	{
		RequestRebuild();
	}
}

void SAffiliationRelationshipList::HandleAssetRenamed(const FAssetData& AssetData, const FString& OldObjectPath)
{
	HandleAssetAddedOrRemoved(AssetData);
}

#undef LOCTEXT_NAMESPACE