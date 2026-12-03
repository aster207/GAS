// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/HeroGameplayAbility_HitReact.h"

#include "Abilities/GameplayAbilityTypes.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Animation/AnimMontage.h"
#include "Characters/WarriorHeroCharacter.h"
#include "WarriorFunctionLibrary.h"
#include "WarriorGameplayTags.h"

UHeroGameplayAbility_HitReact::UHeroGameplayAbility_HitReact()
{
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;

	//由 Shared.Event.HitReact 游戏事件触发，而不是输入触发
	FAbilityTriggerData TriggerData;
	TriggerData.TriggerTag = WarriorGameplayTags::Shared_Event_HitReact;
	TriggerData.TriggerSource = EGameplayAbilityTriggerSource::GameplayEvent;
	AbilityTriggers.Add(TriggerData);

	AbilityTags.AddTag(WarriorGameplayTags::Shared_Ability_HitReact);

	//受击期间：继承来的受击能力不会再触发，死亡后也不触发
	ActivationOwnedTags.AddTag(WarriorGameplayTags::Shared_Ability_HitReact);
	ActivationBlockedTags.AddTag(WarriorGameplayTags::Shared_Ability_HitReact);
	ActivationBlockedTags.AddTag(WarriorGameplayTags::Shared_Status_Dead);

	//受击打断攻击/翻滚，并在受击动画期间禁止它们再次激活
	CancelAbilitiesWithTag.AddTag(WarriorGameplayTags::Player_Ability_Attack);
	CancelAbilitiesWithTag.AddTag(WarriorGameplayTags::Player_Ability_Roll);
	BlockAbilitiesWithTag.AddTag(WarriorGameplayTags::Player_Ability_Attack);
	BlockAbilitiesWithTag.AddTag(WarriorGameplayTags::Player_Ability_Roll);
}

void UHeroGameplayAbility_HitReact::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AWarriorHeroCharacter* Hero = GetHeroCharacterFromActorInfo();
	if (!Hero)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	AActor* Attacker = TriggerEventData ? const_cast<AActor*>(TriggerEventData->Instigator.Get()) : nullptr;

	//优先使用攻击方事件里携带的方向标签
	FGameplayTag DirectionTag;
	if (TriggerEventData)
	{
		const FGameplayTag DirectionCandidates[] =
		{
			WarriorGameplayTags::Shared_Status_HitReact_Front,
			WarriorGameplayTags::Shared_Status_HitReact_Left,
			WarriorGameplayTags::Shared_Status_HitReact_Right,
			WarriorGameplayTags::Shared_Status_HitReact_Back
		};

		for (const FGameplayTag& Candidate : DirectionCandidates)
		{
			if (TriggerEventData->TargetTags.HasTagExact(Candidate))
			{
				DirectionTag = Candidate;
				break;
			}
		}
	}

	//事件里没带方向就按攻击者相对位置自己算（教程同款）
	if (!DirectionTag.IsValid() && Attacker)
	{
		float AngleDifference = 0.f;
		DirectionTag = UWarriorFunctionLibrary::ComputeHitReactDirectionTag(Attacker, Hero, AngleDifference);
	}

	if (!DirectionTag.IsValid())
	{
		DirectionTag = WarriorGameplayTags::Shared_Status_HitReact_Front;
	}

	//按方向标签取蒙太奇；缺某个方向时先退回 Front，再不行取任意一个
	UAnimMontage* MontageToPlay = nullptr;
	if (const TObjectPtr<UAnimMontage>* FoundMontage = HitReactMontages.Find(DirectionTag))
	{
		MontageToPlay = *FoundMontage;
	}
	if (!MontageToPlay)
	{
		if (const TObjectPtr<UAnimMontage>* FrontMontage = HitReactMontages.Find(WarriorGameplayTags::Shared_Status_HitReact_Front))
		{
			MontageToPlay = *FrontMontage;
		}
	}
	if (!MontageToPlay)
	{
		for (const TPair<FGameplayTag, TObjectPtr<UAnimMontage>>& Pair : HitReactMontages)
		{
			if (Pair.Value)
			{
				MontageToPlay = Pair.Value;
				break;
			}
		}
	}

	if (!MontageToPlay)
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
		this, NAME_None, MontageToPlay);

	MontageTask->OnCompleted.AddDynamic(this, &UHeroGameplayAbility_HitReact::OnHitReactMontageEnded);
	MontageTask->OnBlendOut.AddDynamic(this, &UHeroGameplayAbility_HitReact::OnHitReactMontageEnded);
	MontageTask->OnInterrupted.AddDynamic(this, &UHeroGameplayAbility_HitReact::OnHitReactMontageEnded);
	MontageTask->OnCancelled.AddDynamic(this, &UHeroGameplayAbility_HitReact::OnHitReactMontageEnded);
	MontageTask->ReadyForActivation();
}

void UHeroGameplayAbility_HitReact::OnHitReactMontageEnded()
{
	if (IsActive())
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
	}
}
