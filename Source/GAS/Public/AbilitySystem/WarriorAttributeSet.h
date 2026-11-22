// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "AttributeSet.h"
#include "WarriorAttributeSet.generated.h"
//调用此宏会展开成四个引擎宏
#define ATTRIBUTE_ACCESSORS(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_PROPERTY_GETTER(ClassName, PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_GETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_SETTER(PropertyName) \
GAMEPLAYATTRIBUTE_VALUE_INITTER(PropertyName)
class IPawnUIInterface;
/**
 * GAS的属性容器，用来存放角色的各类数值，如血量、蓝量、耐力等
 */
UCLASS()
class GAS_API UWarriorAttributeSet : public UAttributeSet
{
	GENERATED_BODY()
public:
	UWarriorAttributeSet();
	
	virtual void PostGameplayEffectExecute(const struct FGameplayEffectModCallbackData& Data) override;
	
	UPROPERTY(BlueprintReadOnly,Category = "Health")
	FGameplayAttributeData CurrentHealth;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, CurrentHealth)
	
	UPROPERTY(BlueprintReadOnly,Category = "Health")
	FGameplayAttributeData MaxHealth;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, MaxHealth)
	
	UPROPERTY(BlueprintReadOnly,Category = "Rage")
	FGameplayAttributeData CurrentRage;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, CurrentRage)
	
	UPROPERTY(BlueprintReadOnly,Category = "Rage")
	FGameplayAttributeData MaxRage;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, MaxRage)
	
	UPROPERTY(BlueprintReadOnly,Category = "Damage")
	FGameplayAttributeData AttackPower;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, AttackPower)
	
	UPROPERTY(BlueprintReadOnly,Category = "Damage")
	FGameplayAttributeData DefensePower;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, DefensePower)
	
	UPROPERTY(BlueprintReadOnly,Category = "Damage")
	FGameplayAttributeData DamageTaken;
	ATTRIBUTE_ACCESSORS(UWarriorAttributeSet, DamageTaken)
private:
	TWeakInterfacePtr<IPawnUIInterface> CachedPawnUIInterface;//缓存接口指针（对象地址加弱引用），函数地址来自vtable，->调用时才确定
	//因为每次掉血都会执行，每一次都cast一遍接口很浪费，于是在第一次拿到后缓存起来
	//用弱指针是因为当角色在游戏中被销毁时，该指针自动失效，不会变成悬空指针
};
