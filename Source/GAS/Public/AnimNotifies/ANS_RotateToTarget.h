// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_RotateToTarget.generated.h"

/**
 * 蒙太奇里的"转向目标"窗口：不依赖骨骼根节点 / Root Motion。
 * 窗口激活期间每帧把角色（整个 Actor，包括胶囊体）朝向 AI 当前目标旋转。
 * 适合没有 Root Bone 的怪物资产：把通知窗口拖到抬手→出刀之间即可。
 */
UCLASS(meta = (DisplayName = "Rotate To Target"))
class GAS_API UANS_RotateToTarget : public UAnimNotifyState
{
	GENERATED_BODY()
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float FrameDeltaTime, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;

	/** 每帧插值转向的速度；数值越大转得越快 */
	UPROPERTY(EditAnywhere, Category = "Rotation", meta = (ClampMin = "0.0"))
	float RotationInterpSpeed;

	/** 窗口开始时立刻转到目标（适合需要"瞬间锁定"的攻击） */
	UPROPERTY(EditAnywhere, Category = "Rotation")
	bool bSnapOnBegin;

	/** 只修改 Yaw（水平朝向），忽略俯仰/翻滚 */
	UPROPERTY(EditAnywhere, Category = "Rotation")
	bool bYawOnly;

	/** 从 AI 黑板读取目标 Actor 的键名，通常和 BT 里的 TargetActor 一致 */
	UPROPERTY(EditAnywhere, Category = "Target")
	FName TargetBlackboardKey;

	/** 调试用：窗口期间画出指向目标的红线 */
	UPROPERTY(EditAnywhere, Category = "Debug")
	bool bDrawDebugLine;
};
