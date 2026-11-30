// Fill out your copyright notice in the Description page of Project Settings.

#include "AnimInstances/WarriorCharacterAnimInstance.h"

#include "SceneRenderTargetParameters.h"
#include "Characters/WarriorBaseCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "KismetAnimationLibrary.h"

void UWarriorCharacterAnimInstance::NativeInitializeAnimation()
{
	OwningCharacter = Cast<AWarriorBaseCharacter>(TryGetPawnOwner());
	if (OwningCharacter)
	{
		OwningMovementComponent = OwningCharacter->GetCharacterMovement();
	}
	
	//Super::NativeInitializeAnimation();
}

void UWarriorCharacterAnimInstance::NativeThreadSafeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
	if (!OwningCharacter || !OwningMovementComponent)
	{
		return;
	}
	GroundSpeed = OwningCharacter->GetVelocity().Size2D();
	bHasAcceleration = OwningMovementComponent->GetCurrentAcceleration().SizeSquared2D()>0.f;
	
	LocomotionDirection = UKismetAnimationLibrary::CalculateDirection(OwningCharacter->GetVelocity(), OwningCharacter->GetActorRotation());
	
	bIsFalling = OwningMovementComponent->IsFalling();
	LateralSpeed = FVector::DotProduct(OwningCharacter->GetVelocity(),OwningCharacter->GetActorRightVector());

	//滞后判定移动：上升沿用高阈值、下降沿用低阈值，避免根运动停止后的速度残值让 Idle/Move 状态来回跳（抽帧）
	if (!bIsMoving && GroundSpeed > SpeedToStartMoving)
	{
		bIsMoving = true;
	}
	else if (bIsMoving && GroundSpeed < SpeedToStopMoving)
	{
		bIsMoving = false;
	}
	const bool bLandedThisFrame = bWasFalling && !bIsFalling;
	if (bLandedThisFrame)
	{
		bIsLandingWhileMobile = OwningMovementComponent->Velocity.Size2D() > SpeedWhenStopping;
	}
	bWasFalling = bIsFalling;
	if (GroundSpeed > SpeedThresholdForRotationRate)
	{
		const float YawDelta = (OwningCharacter->GetVelocity().Rotation() - OwningCharacter->GetActorRotation()).GetNormalized().Yaw;
		RotationRate = FMath::Clamp(-YawDelta/45,-1.f,1.f);
	}
	else
	{
		//速度太低时 Yaw 方向不稳定（近零向量方向无定义），直接归零，避免抽出一个转向帧
		RotationRate = 0.f;
	}
	//Super::NativeThreadSafeUpdateAnimation(DeltaSeconds);
}

