// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_InvincibleWindow.generated.h"

/**
 * 无敌帧窗口：拖到躲避蒙太奇里，窗口期间给角色挂上 Shared.Status.Invincible 标签。
 * 伤害结算（GEExecCalc_DamageTaken）检测到该标签会直接跳过，从而完全不吃伤害。
 */
UCLASS(meta = (DisplayName = "Invincible Window"))
class GAS_API UANS_InvincibleWindow : public UAnimNotifyState
{
	GENERATED_BODY()
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;
};
