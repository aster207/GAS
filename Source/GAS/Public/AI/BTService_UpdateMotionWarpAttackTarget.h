// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTService.h"
#include "BTService_UpdateMotionWarpAttackTarget.generated.h"

/**
 * 每帧把 Blackboard 里的目标 Actor 写入敌人的 MotionWarpingComponent，
 * 生成/刷新名为 WarpTargetName 的移动目标。
 * 蒙太奇里的 Motion Warping 通知（Warp Target Name 填同一个名字）到生效窗口时，
 * 就会把角色朝向（以及可选的位移）修正到该目标上。
 */
UCLASS()
class GAS_API UBTService_UpdateMotionWarpAttackTarget : public UBTService
{
	GENERATED_BODY()

public:
	UBTService_UpdateMotionWarpAttackTarget();

	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;
	virtual FString GetStaticDescription() const override;

protected:
	virtual void TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

	/** 黑板里代表攻击目标的 Actor 键（通常是 TargetActor） */
	UPROPERTY(EditAnywhere, Category = "Target")
	FBlackboardKeySelector InTargetActorKey;

	/** 与蒙太奇 Motion Warping 通知里填写的 Warp Target Name 保持一致 */
	UPROPERTY(EditAnywhere, Category = "MotionWarping")
	FName WarpTargetName;
};
