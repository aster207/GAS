// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WarriorHeroGameplayAbility.h"
#include "WarriorCombatAbility.generated.h"

class UAbilityTask_PlayMontageAndWait;
class UAbilityTask_WaitGameplayEvent;

/**
 * 攻击连段技能：技能保持激活，内部用下一段蒙太奇打断当前蒙太奇，实现无后摇。
 * 在蓝图子类里填 ComboMontages（第 0/1/2 段…）、ComboInputTag（=InputTag.LightAttack.Sword）、
 * ComboWindowTag（=Player.Event.ComboWindow）。
 */
UCLASS()
class GAS_API UWarriorCombatAbility : public UWarriorHeroGameplayAbility
{
	GENERATED_BODY()
public:
	UWarriorCombatAbility();

	//~ Begin UGameplayAbility Interface.
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface.

	//当前连段数（1 开始），语义对齐教程里的 CurrentLightAttackComboCount：第 1 刀 = 1、第 2 刀 = 2…
	UFUNCTION(BlueprintPure, Category = "Warrior|Combo")
	int32 GetCurrentComboCount() const { return CurrentComboIndex + 1; }

protected:
	//连段蒙太奇数组，依次被打断
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo")
	TArray<UAnimMontage*> ComboMontages;

	//连段输入事件标签（设成普通攻击的输入标签，例如 InputTag.LightAttack.Sword）
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo")
	FGameplayTag ComboInputTag;

	//可打断窗口标签（设成 Player.Event.ComboWindow）
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo")
	FGameplayTag ComboWindowTag;

	//播放 ComboMontages[CurrentComboIndex]
	void PlayComboMontage();

	UFUNCTION()
	void OnMontageCompleted();

	UFUNCTION()
	void OnComboWindowEvent(FGameplayEventData Payload);

	UFUNCTION()
	void OnComboInputEvent(FGameplayEventData Payload);

	void AdvanceCombo();

	//当前连段下标（0 开始，对应 ComboMontages 数组）。蓝图只读，便于按"第几段"做逻辑。
	UPROPERTY(BlueprintReadOnly, Category = "Warrior|Combo")
	int32 CurrentComboIndex = 0;

	bool bComboWindowOpen = false;
	bool bComboInputBuffered = false;
};
