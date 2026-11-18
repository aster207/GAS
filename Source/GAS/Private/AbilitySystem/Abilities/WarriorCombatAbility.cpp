// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/WarriorCombatAbility.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Abilities/Tasks/AbilityTask_WaitGameplayEvent.h"
#include "Characters/WarriorHeroCharacter.h"

UWarriorCombatAbility::UWarriorCombatAbility()
{
	//连段技能必须常驻一个实例，否则每次按键 TryActivateAbility 都会新建实例、从头播第 0 段。
	//默认是 InstancedPerExecution，改成 InstancedPerActor 后，"已激活"的实例就不会被再次激活。
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
}

void UWarriorCombatAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	//每次真正激活都从第 0 段开始
	CurrentComboIndex = 0;
	bComboWindowOpen = false;
	bComboInputBuffered = false;

	//监听"可打断窗口"事件——只在激活时装一次，别在每次换蒙太奇时重复装，否则会重复订阅、一次按键触发多次连段
	UAbilityTask_WaitGameplayEvent* WindowTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, ComboWindowTag, nullptr, /*OnlyTriggerOnce=*/false, /*OnlyMatchExact=*/true);
	WindowTask->EventReceived.AddDynamic(this, &UWarriorCombatAbility::OnComboWindowEvent);
	WindowTask->ReadyForActivation();

	//监听连段输入事件
	UAbilityTask_WaitGameplayEvent* InputTask = UAbilityTask_WaitGameplayEvent::WaitGameplayEvent(
		this, ComboInputTag, nullptr, /*OnlyTriggerOnce=*/false, /*OnlyMatchExact=*/true);
	InputTask->EventReceived.AddDynamic(this, &UWarriorCombatAbility::OnComboInputEvent);
	InputTask->ReadyForActivation();

	PlayComboMontage();
}

void UWarriorCombatAbility::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UWarriorCombatAbility::PlayComboMontage()
{
	if (!ComboMontages.IsValidIndex(CurrentComboIndex))
	{
		EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
		return;
	}

	//出刀前先吸附：找身前最近的敌人，平滑转身并贴近到攻击距离。
	//放在 Play 之前，转身和位移从蒙太奇开始的那一刻就开始，不会出现"先朝空气砍一刀再转身"
	if (bEnableAttackSnap)
	{
		if (AWarriorHeroCharacter* HeroCharacter = GetHeroCharacterFromActorInfo())
		{
			HeroCharacter->TrySnapToAttackTarget(
				AttackSnapSearchRadius,
				AttackSnapHalfAngle,
				AttackSnapPreferredDistance,
				AttackSnapDuration,
				bAttackSnapRequireLineOfSight
			);
		}
	}

	//播放当前蒙太奇。它和上一段在同一个 Slot 上，一旦 Play 被调用，
	//上一段就被打断并淡出——"无后摇"就是这里来的。
	UAbilityTask_PlayMontageAndWait* MontageTask =
		UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this, TEXT("ComboMontage"), ComboMontages[CurrentComboIndex],
			/*Rate=*/1.f, /*StartSection=*/NAME_None, /*bStopWhenAbilityEnds=*/true,
			/*AnimRootMotionTranslationScale=*/1.f, /*StartTimeSeconds=*/0.f,
			/*bAllowInterruptAfterBlendOut=*/false);

	//只关心"自然播完"。打断/淡出时故意不绑，避免连段切换时误结束技能。
	MontageTask->OnCompleted.AddDynamic(this, &UWarriorCombatAbility::OnMontageCompleted);
	MontageTask->ReadyForActivation();
}

void UWarriorCombatAbility::OnComboWindowEvent(FGameplayEventData Payload)
{
	bComboWindowOpen = Payload.EventMagnitude > 0.f;

	//玩家在窗口打开前就按了输入（预输入），窗口一开立刻接下一段，手感更跟手
	if (bComboWindowOpen && bComboInputBuffered)
	{
		bComboInputBuffered = false;
		AdvanceCombo();
	}
}

void UWarriorCombatAbility::OnComboInputEvent(FGameplayEventData Payload)
{
	if (bComboWindowOpen)
	{
		AdvanceCombo();
	}
	else
	{
		//还没到可打断点，先缓存输入，等窗口打开再接
		bComboInputBuffered = true;
	}
}

void UWarriorCombatAbility::AdvanceCombo()
{
	CurrentComboIndex = (CurrentComboIndex + 1) % ComboMontages.Num();
	bComboWindowOpen = false;
	bComboInputBuffered = false;
	PlayComboMontage(); //新蒙太奇打断旧蒙太奇
}

void UWarriorCombatAbility::OnMontageCompleted()
{
	//最后一段（或单发）自然播完 → 结束技能
	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}
