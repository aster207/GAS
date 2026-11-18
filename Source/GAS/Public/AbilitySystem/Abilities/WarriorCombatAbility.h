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

#pragma region AttackSnap
	//攻击吸附：每段连击出刀前，自动转向并贴近镜头前方最近的敌人
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo|AttackSnap")
	bool bEnableAttackSnap = true;

	//搜索半径（cm）
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo|AttackSnap",
		meta = (EditCondition = "bEnableAttackSnap", ClampMin = "0.0"))
	float AttackSnapSearchRadius = 500.f;

	//身前扇形的半角（度）：60 表示角色正前方左右各 60°、总共 120° 的范围
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo|AttackSnap",
		meta = (EditCondition = "bEnableAttackSnap", ClampMin = "0.0", ClampMax = "180.0"))
	float AttackSnapHalfAngle = 60.f;

	//吸附结束时与敌人保持的距离（cm）：大约是一刀能砍到的距离
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo|AttackSnap",
		meta = (EditCondition = "bEnableAttackSnap", ClampMin = "0.0"))
	float AttackSnapPreferredDistance = 150.f;

	//滑过去所用的时间（秒）
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo|AttackSnap",
		meta = (EditCondition = "bEnableAttackSnap", ClampMin = "0.01"))
	float AttackSnapDuration = 0.15f;

	//是否要求视线不被墙体遮挡
	UPROPERTY(EditDefaultsOnly, Category = "Warrior|Combo|AttackSnap",
		meta = (EditCondition = "bEnableAttackSnap"))
	bool bAttackSnapRequireLineOfSight = true;
#pragma endregion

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
