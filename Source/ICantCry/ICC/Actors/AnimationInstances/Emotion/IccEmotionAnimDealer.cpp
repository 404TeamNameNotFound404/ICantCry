// Fill out your copyright notice in the Description page of Project Settings.


#include "IccEmotionAnimDealer.h"
#include "ICantCry/ICC/Actors/AI/Mob.h"

// Sets default values for this component's properties
UIccEmotionAnimDealer::UIccEmotionAnimDealer()
{
	PrimaryComponentTick.bCanEverTick = true;

}


void UIccEmotionAnimDealer::BeginPlay()
{
	Super::BeginPlay();

	Init();
}


void UIccEmotionAnimDealer::Init()
{
	Owner = Cast<AMob>(GetOwner());
	if (!Owner) return;
	
	const USkeletalMeshComponent* Cmp = Owner->GetMesh();
	if (!Cmp) return;
	
	AnimationInstance = Cast<UIccEmotionAnimInstance>(Cmp->GetAnimInstance());
	if (AnimationInstance)
	{
		DebugHelper::LogMessage(5, FColor::Orange, 
			"Emotion Animation instance configured correctly");
	}
	
	DeltaBlending = 15.0f;
}

// Called every frame
void UIccEmotionAnimDealer::TickComponent(float DeltaTime, ELevelTick TickType,
                                          FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!AnimationInstance) return;
	
	if (AnimationInstance->bPreEngage)
	{
		AnimationInstance->PreEngageBlending += DeltaTime * DeltaBlending;
		
		if (AnimationInstance->PreEngageBlending >= 1.f)
		{
			AnimationInstance->PreEngageBlending = 1.0f;
		}
	}
}

void UIccEmotionAnimDealer::Idle()
{
	if (!AnimationInstance) return;
	AnimationInstance->bPreEngage = false;
	AnimationInstance->PreEngageBlending = 0.0f;
	AnimationInstance->bIsAttacking = false;
	AnimationInstance->bEngage = false;
}

void UIccEmotionAnimDealer::PlayPreEngage()
{
	if (!AnimationInstance) return;
	AnimationInstance->bPreEngage = true;
	
	if (const UAnimMontage* ActiveMontage = AnimationInstance->GetCurrentActiveMontage())
	{
		DebugHelper::LogMessage(10, FColor::Purple, "Evviva sono entrato");
		AnimationInstance->Montage_SetPlayRate(ActiveMontage, Owner->GetBattleData()->PreEngagePlaybackSpeedForSadness);
	}
}

void UIccEmotionAnimDealer::PlayEngage()
{
	if (!AnimationInstance) return;
	AnimationInstance->bPreEngage = false;
	AnimationInstance->PreEngageBlending = 0.0f;
	AnimationInstance->bEngage = true;
	AnimationInstance->bIsAttacking = true;
	
	if (const UAnimMontage* ActiveMontage = AnimationInstance->GetCurrentActiveMontage())
	{
		DebugHelper::LogMessage(10, FColor::Purple, "Evviva sono entrato");
		AnimationInstance->Montage_SetPlayRate(ActiveMontage, Owner->GetBattleData()->EngagePlaybackSpeedForSadness);
	}
}


