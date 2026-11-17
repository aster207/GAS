// Fill out your copyright notice in the Description page of Project Settings.
//此基类包含英雄、敌怪都需要的能力
#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DataAsset_StartUpDataBase.generated.h"
class UWarriorGameplayAbility;
class UWarriorAbilitySystemComponent;
class UGameplayEffect;
/**
 * 
 */
UCLASS()
class GAS_API UDataAsset_StartUpDataBase : public UDataAsset
{
	GENERATED_BODY()
public:
	//子类中覆盖了一遍此函数
	virtual void GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* InASCToGive,int32 ApplyLevel = 1);

protected:
	UPROPERTY(EditDefaultsOnly,Category="StartUpData")
	TArray < TSubclassOf<UWarriorGameplayAbility> >ActivateOnGivenAbilities;
	
	UPROPERTY(EditDefaultsOnly,Category="StartUpData")
	TArray < TSubclassOf<UWarriorGameplayAbility> >ReactiveAbilities;
	
	UPROPERTY(EditDefaultsOnly,Category="StartUpData")
	TArray < TSubclassOf<UGameplayEffect> > StartUpGameplayEffects;
	
	void GrantAbilities(const TArray < TSubclassOf<UWarriorGameplayAbility> >& InAbilitiesToGive,UWarriorAbilitySystemComponent* InASCToGive,int32 ApplyLevel = 1);
};
