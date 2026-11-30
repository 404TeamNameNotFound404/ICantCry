// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Components/CanvasPanel.h"
#include "Components/TextBlock.h"
#include "IccUiTutorial.generated.h"


UENUM()
enum EIccBattleContainer
{
	Lore,
	Reload,
	ApHighlight
};

/**
 * 
 */
UCLASS(Blueprintable)
class ICANTCRY_API UIccUiTutorial : public UUserWidget
{
	GENERATED_BODY()
	
public:
	void Next(const EIccBattleContainer& To);
	void DisplayApHighlights();
	
protected:
	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* LoreContainer;
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* ReloadContainer;
	UPROPERTY(meta = (BindWidget))
	UCanvasPanel* ApContainer;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* LoreText;
	UPROPERTY(meta = (BindWidget))
	UButton* NextLore;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ReloadText;
	UPROPERTY(meta = (BindWidget))
	UButton* NextReload;
	UPROPERTY(meta = (BindWidget))
	UButton* NextApSequence;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* FirstApDesc;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SecondApDesc;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* ThirdApDesc;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* FourthApDesc;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* FifthApDesc;
	
	UPROPERTY(meta = (BindWidget))
	UTextBlock* SixthApDesc;
	
private:
	UFUNCTION() void NextToReload();
	UFUNCTION() void NextToAp();
	UFUNCTION() void ApSequenceFirst();
	UFUNCTION() void ApSequenceSecond();
	UFUNCTION() void ApSequenceThird();
	UFUNCTION() void ApSequenceFourth();
	UFUNCTION() void ApSequenceFifth();
	UFUNCTION() void ApSequenceSixth();
	
	void DisplayFirstApSequence();
	void DisplaySecondApSequence();
	void DisplayThirdApSequence();
	void DisplayFourthApSequence();
	void DisplayFifthApSequence();
	void DisplaySixthApSequence();
};
