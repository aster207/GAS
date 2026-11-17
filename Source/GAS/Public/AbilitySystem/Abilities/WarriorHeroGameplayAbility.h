// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystem/Abilities/WarriorGameplayAbility.h"
#include "WarriorHeroGameplayAbility.generated.h"
class UHeroCombatComponent;
class AWarriorHeroCharacter;
class AWarriorHeroController;
//class UHeroCombatComponent;
/**
 * 
 */
UCLASS()
class GAS_API UWarriorHeroGameplayAbility : public UWarriorGameplayAbility
{
	GENERATED_BODY()
public:
	//与父类同理，由于技能自己不会自动知道"我的 ASC / 我的角色 / 我的战斗组件是谁，所以写几个纯函数来从ActorInfo里找
	//以此来给诸如RegisterSpawnedWeapon这样的节点提供Target
	UFUNCTION( BlueprintPure,Category = "Warrior|Ability" )
	AWarriorHeroCharacter* GetHeroCharacterFromActorInfo();
	
	UFUNCTION( BlueprintPure,Category = "Warrior|Ability" )
	AWarriorHeroController* GetHeroControllerFromActorInfo();
	
	UFUNCTION( BlueprintPure,Category = "Warrior|Ability" )
	UHeroCombatComponent* GetHeroCombatComponentFromActorInfo();
	
	UFUNCTION( BlueprintPure,Category = "Warrior|Ability" )
	FGameplayEffectSpecHandle MakeHeroDamageEffectSpecHandle(TSubclassOf<UGameplayEffect> EffectClass,float InWeaponBaseDamage, FGameplayTag InCurrentAttackTypeTag,int32 InUsedComboCount);
	
private:
	TWeakObjectPtr<AWarriorHeroCharacter> CachedWarriorHeroCharacter;//UE智能指针
	//由于英雄角色拥有ASC->ASC拥有技能，因此如果此时在技能中指向角色，会造成循环引用（因为GC会判断“还有人在引用”，就不会删）
	//因此反向的那条指引必须写成弱引用——技能只是"记得"英雄在哪，但不许把它锁住。这正是 TWeakObjectPtr 的语义。
	
	TWeakObjectPtr<AWarriorHeroController> CachedWarriorHeroController;
};
