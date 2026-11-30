#pragma once
#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TurnBasedSystem.h"
#include "ICantCry/ICC/Input/ICC_PlayerController.h"
#include "ICantCry/ICC/Mechanics/UI/BattleNotifiers/BattleInfo.h"
#include "ICantCry/ICC/Managers/EnemySpawnManager.h"
#include "ICantCry/ICC/Mechanics/Debugger/IccBattleDebugger.h"
#include "ICantCry/ICC/Mechanics/UI/Tutorials/IccUiTutorial.h"
#include "BattleHandler.generated.h"

UCLASS(Blueprintable)
class ICANTCRY_API ABattleHandler : public AActor
{
	GENERATED_BODY()

public:
	ABattleHandler();


protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	UTurnBasedSystem* GetTurnBasedSystem() const;

	AEnemySpawnManager* GetEnemySpawnManager();

	bool IsControllerPlugged() const;
	
	void Fire(const FVector& DeltaLocation ,const FLinearColor& Color);
	
	void SimulateHurt(const FLinearColor& Color);
	
	void SimulateAura(AICC_Actor* Target ,const float& SpawnRate ,const FLinearColor& Color);
	void SimulateAura(AICC_Actor* Target, const float& SpawnRate , const FLinearColor& Color, const EBuffStatus& Status);
	void IncreaseAura(const float& Value);
	void DecreaseAura(const float& Value);
	void DeactivateAura(const EBuffStatus& Status);
	void DeactivateAura();
	void DeactivateAura(AICC_Actor* Target, const EBuffStatus& Status);
	void SimulateFreezedUp(AICC_Actor* Target, const FLinearColor& Color);
	void SimulateDebuffDef(AICC_Actor* Target);
	void SimulateDebuffAtk(AICC_Actor* Target);
	void DeactivateDebuffAura(const bool& InDebuffAtk);
	
	UBulletData* GetIndifferenceData();
	
	void InitDebugger();
	
	USoundBase* GetShootSfx();
	USoundBase* GetDebuffSfx();
	USoundBase* GetBuffSfx();
	USoundBase* GetEmotionAttackSfx();
	USoundBase* GetFleeSfx();
	USoundBase* GetHealSfx();
	
	void DisplayTutorialApDesc();
	
	UPROPERTY(EditInstanceOnly, BlueprintReadWrite, Category="Tutorial")
	bool bEnableTutorial = false;

private:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, meta = (AllowPrivateAccess = "true"))
	UTurnBasedSystem* TurnBasedSystem;
	
	UPROPERTY()
	AIccBattleDebugger* Debugger;

	/**
	 * Shoot VFX
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	UNiagaraSystem* MuzzleFlash;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	UNiagaraSystem* HurtPrefab;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	UNiagaraSystem* AuraPrefab;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	UNiagaraSystem* FreezedUpPrefab;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	UNiagaraSystem* DebuffAtkPrefab;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	UNiagaraSystem* DebuffDefPrefab;
	
	UPROPERTY() TMap<TEnumAsByte<EBuffStatus>, UNiagaraComponent*> ActiveAuras;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	float AuraDecreaseValue = 30.f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Battle VFX", meta=(AllowPrivateAccess="true"))
	float AuraIncreaseValue = 500.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battle SFX", meta=(AllowPrivateAccess="true"))
	USoundBase* ShootSfx;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battle SFX", meta=(AllowPrivateAccess="true"))
	USoundBase* DebuffSfx;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battle SFX", meta=(AllowPrivateAccess="true"))
	USoundBase* BuffSfx;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battle SFX", meta=(AllowPrivateAccess="true"))
	USoundBase* EmotionAttackSfx;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battle SFX", meta=(AllowPrivateAccess="true"))
	USoundBase* FleeSfx;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Battle SFX", meta=(AllowPrivateAccess="true"))
	USoundBase* HealSfx;
	
	// To convert wasted bullet into indifference if not found
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Turn", meta=(AllowPrivateAccess=true))
	UBulletData* Indifference;
	
	UPROPERTY()
	UNiagaraComponent* Flash;
	
	UPROPERTY()
	UNiagaraComponent* Aura;
	
	UPROPERTY()
	UNiagaraComponent* Freezed;
	
	UPROPERTY()
	UNiagaraComponent* DebuffDef;
	
	UPROPERTY()
	UNiagaraComponent* DebuffAtk;
	
	UPROPERTY()
	FVector BeamPosition;

	UPROPERTY()
	bool bControllerPlugged = false;

	UPROPERTY()
	AEnemySpawnManager* SpawnManager;

	UPROPERTY()
	AICC_PlayerController* PC;
	
	UPROPERTY()
	bool bMovingMuzzle;
	
	UPROPERTY()
	UICantCryGameInstance* Instance;
	
	UPROPERTY()
	FVector StartVfxShootLocation;
	
	UPROPERTY() FTimerHandle BeamTimer;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tutorial", meta=(AllowPrivateAccess="true"))
	TSubclassOf<UIccUiTutorial> TutorialUiSubclass;
	
	UPROPERTY()
	UIccUiTutorial* UiTutorial;
	
	void UpdateMuzzleFlashPosition(const FVector& Location);
};
