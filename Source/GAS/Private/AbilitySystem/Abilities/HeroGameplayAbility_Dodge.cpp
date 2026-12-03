// Fill out your copyright notice in the Description page of Project Settings.


#include "AbilitySystem/Abilities/HeroGameplayAbility_Dodge.h"

#include "AbilitySystem/AbilityTasks/AbilityTask_ExecuteTaskOnTick.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "Abilities/Tasks/AbilityTask_PlayMontageAndWait.h"
#include "Animation/AnimMontage.h"
#include "Characters/WarriorHeroCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "WarriorGameplayTags.h"

UHeroGameplayAbility_Dodge::UHeroGameplayAbility_Dodge()
{
	DodgeDistance = 500.f;
	DodgeDuration = 0.4f;
	bRequireDodgeCancelWindow = true;

	//技能自身的 Asset Tags：用于识别/取消/调试（输入触发仍然走授予时的 InputTag.Roll）
	AbilityTags.AddTag(WarriorGameplayTags::Player_Ability_Roll);

	//翻滚期间角色身上挂着 Rolling 标签：既能被后续逻辑识别，也能阻止翻滚自身重复触发
	ActivationOwnedTags.AddTag(WarriorGameplayTags::Player_Status_Rolling);
	ActivationBlockedTags.AddTag(WarriorGameplayTags::Player_Status_Rolling);
	ActivationBlockedTags.AddTag(WarriorGameplayTags::Shared_Status_Dead);

	//技能激活时自动取消所有带攻击父标签的技能（轻击/重击都挂在 Player.Ability.Attack 下）
	CancelAbilitiesWithTag.AddTag(WarriorGameplayTags::Player_Ability_Attack);
}

bool UHeroGameplayAbility_Dodge::CanActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags,
	const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	if (ActorInfo && bRequireDodgeCancelWindow)
	{
		const UAbilitySystemComponent* AbilitySystemComponent = ActorInfo->AbilitySystemComponent.Get();

		//正在攻击、且攻击蒙太奇还没进入 Dodge Cancel Window：这次翻滚输入无效
		const bool bAttackActive = IsAttackAbilityActive(AbilitySystemComponent);
		const bool bCancelWindowOpen = AbilitySystemComponent &&
			AbilitySystemComponent->HasMatchingGameplayTag(WarriorGameplayTags::Player_Status_DodgeCancelWindow);

		if (bAttackActive && !bCancelWindowOpen)
		{
			return false;
		}
	}

	return true;
}

void UHeroGameplayAbility_Dodge::ActivateAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	const FGameplayEventData* TriggerEventData)
{
	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);

	AWarriorHeroCharacter* Hero = GetHeroCharacterFromActorInfo();
	if (!Hero || !CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	//攻击已经被 CancelAbilitiesWithTag 取消掉了；清掉窗口标签，避免蒙太奇被打断时标签残留
	if (UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponentFromActorInfo())
	{
		AbilitySystemComponent->RemoveLooseGameplayTag(WarriorGameplayTags::Player_Status_DodgeCancelWindow);
	}

	//方向优先级：当前移动输入（相机相对，W+D 会得到斜向）→ 控制器朝向 → 角色正前方
	FVector DodgeDirection = Hero->GetCharacterMovement()->GetLastInputVector();
	DodgeDirection.Z = 0.f;

	if (DodgeDirection.IsNearlyZero())
	{
		if (const AController* OwningController = Hero->GetController())
		{
			DodgeDirection = OwningController->GetControlRotation().Vector();
		}
		else
		{
			DodgeDirection = Hero->GetActorForwardVector();
		}
		DodgeDirection.Z = 0.f;
	}

	if (DodgeDirection.IsNearlyZero())
	{
		DodgeDirection = Hero->GetActorForwardVector();
	}
	DodgeDirection.Normalize();

	DodgeStartLocation = Hero->GetActorLocation();
	DodgeEndLocation = DodgeStartLocation + DodgeDirection * DodgeDistance;
	DodgeEndLocation.Z = DodgeStartLocation.Z;
	DodgeElapsed = 0.f;

	//让模型朝向位移方向；位移期间关掉"朝移动方向转身"，由这里接管朝向
	Hero->SetActorRotation(FRotator(0.f, DodgeDirection.Rotation().Yaw, 0.f));
	bSavedOrientRotationToMovement = Hero->GetCharacterMovement()->bOrientRotationToMovement;
	bMovementSettingsSaved = true;
	Hero->GetCharacterMovement()->bOrientRotationToMovement = false;
	Hero->GetCharacterMovement()->StopMovementImmediately();

	//蒙太奇：在 BP 子类里指定；没有指定时也能只做位移（方便先测试逻辑）
	if (DodgeMontage)
	{
		UAbilityTask_PlayMontageAndWait* MontageTask = UAbilityTask_PlayMontageAndWait::CreatePlayMontageAndWaitProxy(
			this, NAME_None, DodgeMontage);

		//被别的蒙太奇/受击打断时，立刻收尾，避免角色继续滑行
		MontageTask->OnInterrupted.AddDynamic(this, &UHeroGameplayAbility_Dodge::OnDodgeMontageInterrupted);
		MontageTask->OnCancelled.AddDynamic(this, &UHeroGameplayAbility_Dodge::OnDodgeMontageInterrupted);
		MontageTask->ReadyForActivation();
	}

	//逐帧位移
	UAbilityTask_ExecuteTaskOnTick* TickTask = UAbilityTask_ExecuteTaskOnTick::ExecuteTaskOnTick(this);
	TickTask->OnAbilityTaskTick.AddDynamic(this, &UHeroGameplayAbility_Dodge::OnDodgeTick);
	TickTask->ReadyForActivation();
}

void UHeroGameplayAbility_Dodge::EndAbility(const FGameplayAbilitySpecHandle Handle,
	const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo,
	bool bReplicateEndAbility, bool bWasCancelled)
{
	if (AWarriorHeroCharacter* Hero = GetHeroCharacterFromActorInfo())
	{
		if (bMovementSettingsSaved)
		{
			Hero->GetCharacterMovement()->bOrientRotationToMovement = bSavedOrientRotationToMovement;
			bMovementSettingsSaved = false;
		}
	}

	//兜底：万一蒙太奇的无敌窗口没正常结束，也不要让无敌标签留在身上
	if (UAbilitySystemComponent* AbilitySystemComponent = GetAbilitySystemComponentFromActorInfo())
	{
		AbilitySystemComponent->RemoveLooseGameplayTag(WarriorGameplayTags::Shared_Status_Invincible);
	}

	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

void UHeroGameplayAbility_Dodge::OnDodgeTick(float DeltaTime)
{
	if (!IsActive())
	{
		return;
	}

	AWarriorHeroCharacter* Hero = GetHeroCharacterFromActorInfo();
	if (!Hero)
	{
		FinishDodge();
		return;
	}

	DodgeElapsed += DeltaTime;
	const float RawAlpha = FMath::Clamp(DodgeElapsed / FMath::Max(DodgeDuration, 0.01f), 0.f, 1.f);
	//smoothstep：起步轻、中间快、结尾收，手感比线性插值好
	const float MoveAlpha = RawAlpha * RawAlpha * (3.f - 2.f * RawAlpha);

	//压住水平速度，避免 CharacterMovement 的移动和我们的逐帧位移打架
	FVector Velocity = Hero->GetCharacterMovement()->Velocity;
	Velocity.X = 0.f;
	Velocity.Y = 0.f;
	Hero->GetCharacterMovement()->Velocity = Velocity;

	//bSweep=true：撞墙会被胶囊挡住，不会穿墙
	Hero->SetActorLocation(FMath::Lerp(DodgeStartLocation, DodgeEndLocation, MoveAlpha), true);

	if (RawAlpha >= 1.f)
	{
		FinishDodge();
	}
}

void UHeroGameplayAbility_Dodge::OnDodgeMontageInterrupted()
{
	if (IsActive())
	{
		FinishDodge();
	}
}

bool UHeroGameplayAbility_Dodge::IsAttackAbilityActive(const UAbilitySystemComponent* AbilitySystemComponent) const
{
	if (!AbilitySystemComponent)
	{
		return false;
	}

	for (const FGameplayAbilitySpec& AbilitySpec : AbilitySystemComponent->GetActivatableAbilities())
	{
		if (AbilitySpec.IsActive() && AbilitySpec.Ability &&
			AbilitySpec.Ability->AbilityTags.HasTag(WarriorGameplayTags::Player_Ability_Attack))
		{
			return true;
		}
	}

	return false;
}

void UHeroGameplayAbility_Dodge::FinishDodge()
{
	if (!IsActive())
	{
		return;
	}

	if (AWarriorHeroCharacter* Hero = GetHeroCharacterFromActorInfo())
	{
		UCharacterMovementComponent* MovementComponent = Hero->GetCharacterMovement();

		//精确落到终点（bSweep 仍会被墙挡住）
		Hero->SetActorLocation(DodgeEndLocation, true);

		//躲避期间每帧都把水平速度清零了；结束时要把"动量"交还给 CharacterMovement。
		//玩家还按着方向 -> 直接以当前输入方向给到最大移动速度，下一帧 AnimBP 就会选 Run 而不是 Idle；
		//没按方向 -> 速度保持 0，自然回到 Idle/待机。
		FVector ExitInput = MovementComponent->GetLastInputVector();
		ExitInput.Z = 0.f;
		if (!ExitInput.IsNearlyZero())
		{
			ExitInput = ExitInput.GetClampedToMaxSize(1.f);
			MovementComponent->Velocity = ExitInput * MovementComponent->GetMaxSpeed();
		}
		else
		{
			MovementComponent->Velocity = FVector::ZeroVector;
		}
	}

	EndAbility(CurrentSpecHandle, CurrentActorInfo, CurrentActivationInfo, true, false);
}
