// Fill out your copyright notice in the Description page of Project Settings.


#include "IccUiTutorial.h"

void UIccUiTutorial::Next(const EIccBattleContainer& To)
{
	switch (To)
	{
	case Lore:
		{
			LoreContainer->SetVisibility(ESlateVisibility::Visible);
			ReloadContainer->SetVisibility(ESlateVisibility::Hidden);
			ApContainer->SetVisibility(ESlateVisibility::Hidden);
		}break;
	case Reload:
		{
			ReloadContainer->SetVisibility(ESlateVisibility::Visible);
			LoreContainer->SetVisibility(ESlateVisibility::Hidden);
			ApContainer->SetVisibility(ESlateVisibility::Hidden);
		}break;
	case ApHighlight:
		{
			ApContainer->SetVisibility(ESlateVisibility::Visible);
			LoreContainer->SetVisibility(ESlateVisibility::Hidden);
			ReloadContainer->SetVisibility(ESlateVisibility::Hidden);
		}break;
	default:
		break;
	}
}

void UIccUiTutorial::DisplayApHighlights()
{
	Next(ApHighlight);
}

void UIccUiTutorial::NativeConstruct()
{
	Super::NativeConstruct();
	
	LoreContainer->SetVisibility(ESlateVisibility::Visible);
	ReloadContainer->SetVisibility(ESlateVisibility::Hidden);
	ApContainer->SetVisibility(ESlateVisibility::Hidden);
	FirstApDesc->SetVisibility(ESlateVisibility::Visible);
	SecondApDesc->SetVisibility(ESlateVisibility::Hidden);
	ThirdApDesc->SetVisibility(ESlateVisibility::Hidden);
	FourthApDesc->SetVisibility(ESlateVisibility::Hidden);
	FifthApDesc->SetVisibility(ESlateVisibility::Hidden);
	SixthApDesc->SetVisibility(ESlateVisibility::Hidden);
	FirstApDesc->SetVisibility(ESlateVisibility::Hidden);
	SecondApDesc->SetVisibility(ESlateVisibility::Hidden);
	FourthApDesc->SetVisibility(ESlateVisibility::Hidden);
	FifthApDesc->SetVisibility(ESlateVisibility::Hidden);
	SixthApDesc->SetVisibility(ESlateVisibility::Hidden);
	
	NextLore->OnClicked.AddDynamic(this, &UIccUiTutorial::NextToReload);
	NextReload->OnClicked.AddDynamic(this, &UIccUiTutorial::NextToAp);
	NextApSequence->OnClicked.AddDynamic(this, &UIccUiTutorial::ApSequenceFirst);
}

void UIccUiTutorial::NextToReload()
{
	Next(EIccBattleContainer::Reload);
}

void UIccUiTutorial::NextToAp()
{
	LoreContainer->SetVisibility(ESlateVisibility::Hidden);
	ReloadContainer->SetVisibility(ESlateVisibility::Hidden);
	//Next(EIccBattleContainer::ApHighlight);
}

void UIccUiTutorial::ApSequenceFirst()
{
	DisplayFirstApSequence();
}

void UIccUiTutorial::ApSequenceSecond()
{
	DisplaySecondApSequence();
}

void UIccUiTutorial::ApSequenceThird()
{
	DisplayThirdApSequence();
}

void UIccUiTutorial::ApSequenceFourth()
{
	DisplayFourthApSequence();
}

void UIccUiTutorial::ApSequenceFifth()
{
	DisplayFifthApSequence();
}

void UIccUiTutorial::ApSequenceSixth()
{
	DisplaySixthApSequence();
}

void UIccUiTutorial::DisplayFirstApSequence()
{
	FirstApDesc->SetVisibility(ESlateVisibility::Visible);
	SecondApDesc->SetVisibility(ESlateVisibility::Hidden);
	NextApSequence->OnClicked.RemoveDynamic(this, &UIccUiTutorial::ApSequenceFirst);
	NextApSequence->OnClicked.AddDynamic(this, &UIccUiTutorial::ApSequenceSecond);
}

void UIccUiTutorial::DisplaySecondApSequence()
{
	SecondApDesc->SetVisibility(ESlateVisibility::Visible);
	FirstApDesc->SetVisibility(ESlateVisibility::Hidden);
	NextApSequence->OnClicked.RemoveDynamic(this, &UIccUiTutorial::ApSequenceSecond);
	NextApSequence->OnClicked.AddDynamic(this, &UIccUiTutorial::ApSequenceThird);
}

void UIccUiTutorial::DisplayThirdApSequence()
{
	ThirdApDesc->SetVisibility(ESlateVisibility::Visible);
	FirstApDesc->SetVisibility(ESlateVisibility::Hidden);
	SecondApDesc->SetVisibility(ESlateVisibility::Hidden);
	FourthApDesc->SetVisibility(ESlateVisibility::Hidden);
	FifthApDesc->SetVisibility(ESlateVisibility::Hidden);
	SixthApDesc->SetVisibility(ESlateVisibility::Hidden);
	NextApSequence->OnClicked.RemoveDynamic(this, &UIccUiTutorial::ApSequenceThird);
	NextApSequence->OnClicked.AddDynamic(this, &UIccUiTutorial::ApSequenceFourth);
}

void UIccUiTutorial::DisplayFourthApSequence()
{
	FourthApDesc->SetVisibility(ESlateVisibility::Visible);
	ThirdApDesc->SetVisibility(ESlateVisibility::Hidden);
	FirstApDesc->SetVisibility(ESlateVisibility::Hidden);
	SecondApDesc->SetVisibility(ESlateVisibility::Hidden);
	FifthApDesc->SetVisibility(ESlateVisibility::Hidden);
	SixthApDesc->SetVisibility(ESlateVisibility::Hidden);
	NextApSequence->OnClicked.RemoveDynamic(this, &UIccUiTutorial::ApSequenceFourth);
	NextApSequence->OnClicked.AddDynamic(this, &UIccUiTutorial::ApSequenceFifth);
}

void UIccUiTutorial::DisplayFifthApSequence()
{
	FifthApDesc->SetVisibility(ESlateVisibility::Visible);
	ThirdApDesc->SetVisibility(ESlateVisibility::Hidden);
	FirstApDesc->SetVisibility(ESlateVisibility::Hidden);
	SecondApDesc->SetVisibility(ESlateVisibility::Hidden);
	FourthApDesc->SetVisibility(ESlateVisibility::Hidden);
	SixthApDesc->SetVisibility(ESlateVisibility::Hidden);
	NextApSequence->OnClicked.RemoveDynamic(this, &UIccUiTutorial::ApSequenceFifth);
	NextApSequence->OnClicked.AddDynamic(this, &UIccUiTutorial::ApSequenceSixth);
}

void UIccUiTutorial::DisplaySixthApSequence()
{
	SixthApDesc->SetVisibility(ESlateVisibility::Visible);
	ThirdApDesc->SetVisibility(ESlateVisibility::Hidden);
	FirstApDesc->SetVisibility(ESlateVisibility::Hidden);
	SecondApDesc->SetVisibility(ESlateVisibility::Hidden);
	FourthApDesc->SetVisibility(ESlateVisibility::Hidden);
	FifthApDesc->SetVisibility(ESlateVisibility::Hidden);
	NextApSequence->OnClicked.RemoveDynamic(this, &UIccUiTutorial::ApSequenceSixth);
}
