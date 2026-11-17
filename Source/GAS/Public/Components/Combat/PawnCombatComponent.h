// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/PawnExtensionComponentBase.h"
#include "GameplayTagContainer.h"
#include "PawnCombatComponent.generated.h"
class AWarriorWeaponBase;
UENUM(BlueprintType)
enum class EToggleDamageType : uint8
{
	CurrentEquippedWeapon,
	LeftHand,
	RightHand
};
/**
 * 
 */
UCLASS()
class GAS_API UPawnCombatComponent : public UPawnExtensionComponentBase
{
	GENERATED_BODY()
public:
	//注册武器：武器Actor被spawn出来后，引擎里没有任何东西知道"这把武器叫什么、怎么按名字找到它"
	//所以武器必须先被登记、被赋予一个 Tag，之后才能被"按名索取"
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")//因此在下面的private里建了一张查找表：CharacterCarriedWeaponMap
	void RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister,AWarriorWeaponBase* InWeaponToRegister,bool bRegisterAsEquippedWeapon = false);
	/**bool bRegisterAsEquippedWeapon：将“登记”和“此刻装备的是哪把”两件事分开，登记进通讯录 ≠ 正拿在手上，
	 *装备状态用 CurrentEquippedWeaponTag单独记录，GetCharacterCurrentEquippedWeapon()（:37-44）才能回答"现在手里的那把"**/
	
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	AWarriorWeaponBase* GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet)const;
	
	UPROPERTY(BlueprintReadWrite, Category = "Warrior|Combat")//在装备、卸下武器时，手动设置、清除此标签
	FGameplayTag CurrentEquippedWeaponTag;
	
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	AWarriorWeaponBase* GetCharacterCurrentEquippedWeapon() const;
	
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	void ToggleWeaponCollision(bool bShouldEnable,EToggleDamageType ToggleDamageType = EToggleDamageType::CurrentEquippedWeapon);
	
	virtual void OnHitTargetActor(AActor* HitActor);
	virtual void OnWeaponPulledFromTargetActor(AActor* InteractedActor);
protected:
	TArray<AActor*> OverlappedActors;
	
private:
	TMap<FGameplayTag,AWarriorWeaponBase*> CharacterCarriedWeaponMap;//查找表，允许存储多把武器
	//TMap<KeyType, ValueType>，UE的哈希表容器，FGameplayTag为键，AWarriorWeaponBase*为值
};
