// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WarriorHeroGameplayAbility.h"
#include "HeroGameplayAbility_Dodge.generated.h"

class UAnimMontage;

/**
 * 英雄躲避（替代教程里的翻滚）：
 * - 输入：方向键 + InputTag.Roll（左 Shift）
 * - 没有方向输入时朝角色正前方
 * - 八方向：方向来自移动输入（相机相对），W+D 这类组合会得到斜向
 * - 位移由技能逐帧驱动（AbilityTask_ExecuteTaskOnTick），不依赖 Root Motion
 * - 无敌帧由蒙太奇里的 Invincible Window 通知窗口控制
 * - 攻击中能否打断由攻击蒙太奇里的 Dodge Cancel Window 通知窗口控制
 */
UCLASS()
class GAS_API UHeroGameplayAbility_Dodge : public UWarriorHeroGameplayAbility
{
	GENERATED_BODY()

public:
	UHeroGameplayAbility_Dodge();

	virtual bool CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayTagContainer* SourceTags = nullptr, const FGameplayTagContainer* TargetTags = nullptr,
		OUT FGameplayTagContainer* OptionalRelevantTags = nullptr) const override;

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;

protected:
	UFUNCTION()
	void OnDodgeTick(float DeltaTime);

	UFUNCTION()
	void OnDodgeMontageInterrupted();

	/** 当前是否有攻击技能处于激活状态（轻击/重击，按 Player.Ability.Attack 父标签匹配） */
	bool IsAttackAbilityActive(const UAbilitySystemComponent* AbilitySystemComponent) const;

	/** 结束逐帧位移、恢复移动设置并结束技能 */
	void FinishDodge();

	/** 播放在 BP 子类里指定的躲避蒙太奇 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge")
	TObjectPtr<UAnimMontage> DodgeMontage;

	/** 位移距离（厘米） */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge", meta = (ClampMin = "0.0"))
	float DodgeDistance;

	/** 位移持续时间（秒），建议和躲避蒙太奇的有效时长接近 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge", meta = (ClampMin = "0.01"))
	float DodgeDuration;

	/** true：只有攻击蒙太奇处于 Dodge Cancel Window 内才能打断攻击；false：任何时候都能打断 */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Dodge")
	bool bRequireDodgeCancelWindow;

private:
	FVector DodgeStartLocation = FVector::ZeroVector;
	FVector DodgeEndLocation = FVector::ZeroVector;
	float DodgeElapsed = 0.f;

	bool bMovementSettingsSaved = false;
	bool bSavedOrientRotationToMovement = true;
};
