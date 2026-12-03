// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/BTTaskNode.h"
#include "BTTask_RotateToFaceTarget.generated.h"

/**
 * 任务运行期间保存的上下文：正在转向的 Pawn 和目标 Actor。
 * 用弱指针避免任务还没结束时目标被销毁造成野指针。
 */
struct FRotateToFaceTargetTaskMemory
{
	TWeakObjectPtr<APawn> OwningPawn;
	TWeakObjectPtr<AActor> TargetActor;

	bool IsValid() const
	{
		return OwningPawn.IsValid() && TargetActor.IsValid();
	}

	void Reset()
	{
		OwningPawn.Reset();
		TargetActor.Reset();
	}
};

/**
 * 攻击前的"预转向"任务：把 Pawn 平滑转向黑板里的目标 Actor，
 * 当朝向与目标的夹角小于 AnglePrecision 时返回 Succeeded，行为树才会继续执行后面的攻击任务。
 * 直接 SetActorRotation，不依赖骨骼根节点 / Root Motion。
 */
UCLASS(meta = (DisplayName = "Rotate To Face Target"))
class GAS_API UBTTask_RotateToFaceTarget : public UBTTaskNode
{
	GENERATED_BODY()

public:
	UBTTask_RotateToFaceTarget();

	//~ Begin UBTNode Interface.
	virtual void InitializeFromAsset(UBehaviorTree& Asset) override;
	virtual uint16 GetInstanceMemorySize() const override;
	virtual FString GetStaticDescription() const override;
	//~ End UBTNode Interface.

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	virtual void TickTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds) override;

protected:
	bool HasReachedAnglePrecision(APawn* QueryPawn, AActor* TargetActor) const;

	/** 朝向与目标的夹角小于该值就视为"已对准"（单位：度） */
	UPROPERTY(EditAnywhere, Category = "Face Target", meta = (ClampMin = "0.0"))
	float AnglePrecision;

	/** 每帧插值转向的速度；数值越大转得越快 */
	UPROPERTY(EditAnywhere, Category = "Face Target", meta = (ClampMin = "0.1"))
	float RotationInterpSpeed;

	/** 黑板里代表目标 Actor 的键，通常选 TargetActor */
	UPROPERTY(EditAnywhere, Category = "Face Target")
	FBlackboardKeySelector InTargetToFaceKey;
};
