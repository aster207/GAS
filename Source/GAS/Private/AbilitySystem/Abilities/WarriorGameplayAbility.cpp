// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WarriorGameplayAbility.h"

#include "AbilitySystemBlueprintLibrary.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Characters/WarriorHeroCharacter.h"
#include "Components/Combat/PawnCombatComponent.h"
#include "WarriorFunctionLibrary.h"
#include "WarriorGameplayTags.h"

void UWarriorGameplayAbility::OnGiveAbility(const FGameplayAbilityActorInfo* ActorInfo,
	const FGameplayAbilitySpec& Spec)//OnGiveAbility：很好用的函数，能拿到owner演员、Actor演员、玩家控制器、能力系统组件，甚至是骨骼网格体
{   //const FGameplayAbilitySpec& Spec:指向本次被授予的技能实例数据，里面有它的Handle(唯一编号)、等级、激活状态等
	//传引用避免复制，const表示只读
	Super::OnGiveAbility(ActorInfo, Spec);//宏，用来将父类原始逻辑跑一遍（引擎内部靠它做注册等收尾工作）

	//拿成员变量AbilityActivationPolicy跟枚举值OnGiven比较，只有被配成（授予即激活）的技能才能往下走
	if (AbilityActivationPolicy == EWarriorAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo && !Spec.IsActive())//安全判空，只有拿到技能，且技能未被激活才能激活该技能
		{
			//从ActorInfo中去除角色的能力系统组件，调TryActivateAbility再做一遍能不能激活的检查
			//Spec.Handle:本技能的标号，告诉ASC激活编号为xxx的技能
			ActorInfo->AbilitySystemComponent->TryActivateAbility(Spec.Handle);
		}
	}
}

void UWarriorGameplayAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
	//依然只对“授予即激活”生效
	if (AbilityActivationPolicy == EWarriorAbilityActivationPolicy::OnGiven)
	{
		if (ActorInfo)//判空，由于是要一处技能，可以不判断是否已存在于角色身上
		{
			ActorInfo->AbilitySystemComponent->ClearAbility(Handle);//将拿到的技能从ASC中删除
		}
	}
}

/**下方定义了两个蓝图纯函数**/
UPawnCombatComponent* UWarriorGameplayAbility::GetPawnCombatComponentFromActorInfo() const
{
	return GetAvatarActorFromActorInfo()->FindComponentByClass<UPawnCombatComponent>();//从"这个技能所依附的角色"身上找回战斗组件
}

UWarriorAbilitySystemComponent* UWarriorGameplayAbility::GetWarriorAbilitySystemComponentFromActorInfo() const
{
	return Cast<UWarriorAbilitySystemComponent>(CurrentActorInfo->AbilitySystemComponent);
	//取出当前ActorInfo中的ASC，并向下转型
}

FActiveGameplayEffectHandle UWarriorGameplayAbility::NativeApplyEffectSpecHandleToTarget(AActor* TargetActor,
	const FGameplayEffectSpecHandle& InSpecHandle)
{
	UAbilitySystemComponent* TargetASC = UAbilitySystemBlueprintLibrary::GetAbilitySystemComponent(TargetActor);
	check(TargetASC && InSpecHandle.IsValid());

	const FActiveGameplayEffectHandle AppliedHandle =
		GetWarriorAbilitySystemComponentFromActorInfo()->ApplyGameplayEffectSpecToTarget(*InSpecHandle.Data, TargetASC);

	//敌人攻击命中英雄时，在这里统一发送受击事件。
	//教程是在攻击蓝图里手动发 Shared.Event.HitReact；放到 C++ 基类里，所有近战/远程攻击都自动生效，不用逐个蓝图接线。
	if (AWarriorHeroCharacter* HeroTarget = Cast<AWarriorHeroCharacter>(TargetActor))
	{
		AActor* Attacker = GetAvatarActorFromActorInfo();
		const bool bTargetCanReact = TargetASC && Attacker && Attacker != HeroTarget
			&& !TargetASC->HasMatchingGameplayTag(WarriorGameplayTags::Shared_Status_Dead)
			&& !TargetASC->HasMatchingGameplayTag(WarriorGameplayTags::Shared_Status_Invincible);

		if (bTargetCanReact)
		{
			//根据攻击者相对英雄的方位算出 Front/Left/Right/Back
			float AngleDifference = 0.f;
			const FGameplayTag DirectionTag = UWarriorFunctionLibrary::ComputeHitReactDirectionTag(Attacker, HeroTarget, AngleDifference);

			FGameplayEventData HitReactEventData;
			HitReactEventData.EventTag = WarriorGameplayTags::Shared_Event_HitReact;
			HitReactEventData.Instigator = Attacker;
			HitReactEventData.Target = HeroTarget;
			HitReactEventData.EventMagnitude = AngleDifference;
			HitReactEventData.TargetTags.AddTag(DirectionTag);

			UAbilitySystemBlueprintLibrary::SendGameplayEventToActor(
				HeroTarget,
				WarriorGameplayTags::Shared_Event_HitReact,
				HitReactEventData
			);
		}
	}

	return AppliedHandle;
}

FActiveGameplayEffectHandle UWarriorGameplayAbility::BP_ApplyEffectSpecHandleToTarget(AActor* TargetActor,
	const FGameplayEffectSpecHandle& InSpecHandle, EWarriorSuccessType& OutSuccessType)
{
	FActiveGameplayEffectHandle ActiveGameplayEffectHandle = NativeApplyEffectSpecHandleToTarget(TargetActor, InSpecHandle);
	OutSuccessType = ActiveGameplayEffectHandle.WasSuccessfullyApplied()? EWarriorSuccessType::Successful : EWarriorSuccessType::Failed;
	return ActiveGameplayEffectHandle;
}
