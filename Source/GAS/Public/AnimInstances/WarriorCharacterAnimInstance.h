// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AnimInstances/WarriorBaseAnimInstance.h"
#include "GameFramework/CharacterMovementComponent.h"

#include "WarriorCharacterAnimInstance.generated.h"

class AWarriorBaseCharacter;
/**
 * 
 */
UCLASS()
class GAS_API UWarriorCharacterAnimInstance : public UWarriorBaseAnimInstance
{
	GENERATED_BODY()
public:
	virtual void NativeInitializeAnimation()override;
	virtual void NativeThreadSafeUpdateAnimation(float DeltaSeconds)override;
	
protected:
	UPROPERTY()
	AWarriorBaseCharacter* OwningCharacter;
	
	UPROPERTY()
	UCharacterMovementComponent* OwningMovementComponent;
#pragma region Locomotion
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float RotationRate = 0.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float SpeedWhenStopping = 100.f;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float SpeedRequireForLeap = 800.f;

	//进入"移动"的速度阈值（高于它才判定为移动，吸收根运动停止后的速度残值）
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float SpeedToStartMoving = 20.f;

	//退出"移动"的速度阈值（低于它才回到静止，留出滞后区间，防止 Idle/Move 状态来回跳）
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float SpeedToStopMoving = 5.f;

	//速度低于此值时 RotationRate 直接归零，避免近零速度下 Yaw 方向乱跳
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float SpeedThresholdForRotationRate = 10.f;

	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bIsMoving;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	float LateralSpeed;
	
	UPROPERTY(VisibleDefaultsOnly, BlueprintReadOnly, Category = "AnimData|LocomotionData")
	bool bIsLandingWhileMobile;
	
#pragma endregion 
	
	
	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly,Category = "AnimData|LocomotionData")
	float GroundSpeed;
	
	UPROPERTY(VisibleDefaultsOnly,BlueprintReadOnly,Category = "AnimData|LocomotionData")
	bool bHasAcceleration;
	
	UPROPERTY(BlueprintReadOnly,Category = "Warrior|Animation")
	bool bIsFalling;
	
	UPROPERTY(BlueprintReadOnly,Category = "Warrior|Animation")
	bool bWasFalling;
	
	UPROPERTY(BlueprintReadOnly,Category = "Warrior|Animation")
	float LocomotionDirection;
};
