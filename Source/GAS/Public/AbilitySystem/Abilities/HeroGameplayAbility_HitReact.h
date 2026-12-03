// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "AbilitySystem/Abilities/WarriorHeroGameplayAbility.h"
#include "HeroGameplayAbility_HitReact.generated.h"

class UAnimMontage;

/**
 * 英雄受击反应：由 Shared.Event.HitReact 事件触发（不是输入触发）。
 * - 根据攻击者相对英雄的方位（Front/Left/Back/Right）选择对应方向的受击蒙太奇
 * - 受击时取消并暂时屏蔽攻击、翻滚类技能
 * - 方向标签由攻击方放入事件的 TargetTags；没有的话技能会用攻击者位置自己算（教程同款）
 */
UCLASS()
class GAS_API UHeroGameplayAbility_HitReact : public UWarriorHeroGameplayAbility
{
	GENERATED_BODY()

public:
	UHeroGameplayAbility_HitReact();

	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo,
		const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

protected:
	UFUNCTION()
	void OnHitReactMontageEnded();

	/** 方向标签 -> 受击蒙太奇。键用 Shared.Status.HitReact.Front / Left / Right / Back */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "HitReact")
	TMap<FGameplayTag, TObjectPtr<UAnimMontage>> HitReactMontages;
};
