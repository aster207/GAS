// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "WarriorTypes/WarriorEnumTypes.h"
#include "WarriorGameplayAbility.generated.h"

class UPawnCombatComponent;
class UWarriorAbilitySystemComponent;
UENUM( BlueprintType )
enum class EWarriorAbilityActivationPolicy : uint8
{//新增一个枚举，用来判断是一授予就激活（buff）还是靠按键输入激活（技能）
	OnTriggered,
	OnGiven
};
/**
 * 
 */
UCLASS()
class GAS_API UWarriorGameplayAbility : public UGameplayAbility
{//此类给UGameplayAbility加了一个激活策略开关，让技能自己觉得是“被触发激活”还是“一授予就激活”
	GENERATED_BODY()
protected:
	//~ Begin UGameplayAbility Interface.
	virtual void OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilitySpec& Spec) override;
	virtual void EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled) override;
	//~ End UGameplayAbility Interface.
	
	UPROPERTY( EditDefaultsOnly, Category = "WarriorAbility" )
	EWarriorAbilityActivationPolicy AbilityActivationPolicy = EWarriorAbilityActivationPolicy::OnTriggered;

	/**下方定义了两个蓝图纯函数**/
	//由于技能自己不会自动知道"我的 ASC / 我的角色 / 我的战斗组件是谁，所以写几个纯函数来从ActorInfo里找
	UFUNCTION( BlueprintPure,Category = "Warrior|Ability" )
	UPawnCombatComponent* GetPawnCombatComponentFromActorInfo()const;
	
	UFUNCTION( BlueprintPure,Category = "Warrior|Ability" )
	UWarriorAbilitySystemComponent* GetWarriorAbilitySystemComponentFromActorInfo()const;
	
	FActiveGameplayEffectHandle NativeApplyEffectSpecHandleToTarget(AActor* TargetActor,const FGameplayEffectSpecHandle& InSpecHandle);

	UFUNCTION(BlueprintCallable, Category = "Warrior|Ability",meta = (DisplayName = "Apply Gameplay Effect Spec Handle To Target Actor" , ExpandEnumAsExecs = "OutSuccessType"))
	FActiveGameplayEffectHandle BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor,const FGameplayEffectSpecHandle& InSpecHandle,EWarriorSuccessType& OutSuccessType);
	
};
