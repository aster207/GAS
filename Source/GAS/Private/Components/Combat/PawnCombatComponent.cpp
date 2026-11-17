// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/Combat/PawnCombatComponent.h"
#include "Items/Weapons/WarriorWeaponBase.h"

#include "WarriorDebugHelper.h"
#include "Components/BoxComponent.h"
/**将玩家获取到的武器注册进查找表中，方便后面获取**/
void UPawnCombatComponent::RegisterSpawnedWeapon(FGameplayTag InWeaponTagToRegister,
	AWarriorWeaponBase* InWeaponToRegister, bool bRegisterAsEquippedWeapon)
{
	checkf(!CharacterCarriedWeaponMap.Contains(InWeaponTagToRegister),TEXT("A named named %s has already been added as carried weapon"),*InWeaponTagToRegister.ToString());
	check(InWeaponToRegister);
	
	CharacterCarriedWeaponMap.Emplace(InWeaponTagToRegister,InWeaponToRegister);
	
	InWeaponToRegister->OnWeaponHitTarget.BindUObject(this,&ThisClass::OnHitTargetActor);//由于此函数绑定的是简单委托而非动态多播委托，所以回调函数不需要宏
	InWeaponToRegister->OnWeaponPulledFromTarget.BindUObject(this,&ThisClass::OnWeaponPulledFromTargetActor);
	
	if (bRegisterAsEquippedWeapon)
	{
		CurrentEquippedWeaponTag = InWeaponTagToRegister;
	}
	
}

/**从注册表中按Tag查找玩家现在手上拿着的武器**/
AWarriorWeaponBase* UPawnCombatComponent::GetCharacterCarriedWeaponByTag(FGameplayTag InWeaponTagToGet) const
{
	if (CharacterCarriedWeaponMap.Contains(InWeaponTagToGet))
	{
		if (AWarriorWeaponBase* const* FoundWeapon = CharacterCarriedWeaponMap.Find(InWeaponTagToGet))
		{
			return *FoundWeapon;
		}
	}
	return nullptr;
}

AWarriorWeaponBase* UPawnCombatComponent::GetCharacterCurrentEquippedWeapon() const
{
	if (!CurrentEquippedWeaponTag.IsValid())
	{
	return nullptr;	
	}
	return GetCharacterCarriedWeaponByTag(CurrentEquippedWeaponTag);
}

void UPawnCombatComponent::ToggleWeaponCollision(bool bShouldEnable, EToggleDamageType ToggleDamageType)
{
	if (ToggleDamageType == EToggleDamageType::CurrentEquippedWeapon)
	{
		AWarriorWeaponBase* WeaponToToggle = GetCharacterCurrentEquippedWeapon();
		check(WeaponToToggle);
		UBoxComponent* WeaponBox = WeaponToToggle->GetWeaponCollisionBox();
		if (bShouldEnable)
		{
			//每次挥刀开始清空命中记录，避免上一段的 Contains 守卫拦掉本段命中
			OverlappedActors.Empty();

			//关键点：连段靠蒙太奇打断，上一段末尾的"关碰撞"通知往往执行不到，盒子会一直停在
			//QueryOnly 且仍和目标重叠。此时单纯 Empty 命中记录没用——盒子根本没离开过目标，
			//BeginOverlap 不会再次触发，后续段自然收不到命中事件（只打第一段）。
			//所以这里强制"关→开"一次：关闭时触发 EndOverlap 清掉旧重叠，重新开启时再触发一次
			//BeginOverlap，从而让每一段连击都能重新判定命中。
			WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			WeaponBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
		}
		else
		{
			WeaponBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);
			OverlappedActors.Empty();
		}
	}
	//TODO:Handle body collision boxes
}

void UPawnCombatComponent::OnHitTargetActor(AActor* HitActor)
{
}

void UPawnCombatComponent::OnWeaponPulledFromTargetActor(AActor* InteractedActor)
{
}
