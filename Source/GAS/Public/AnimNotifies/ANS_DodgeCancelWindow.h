// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_DodgeCancelWindow.generated.h"

/**
 * 翻滚打断窗口：拖到攻击蒙太奇里，窗口期间给角色挂上 Player.Status.DodgeCancelWindow 标签。
 * 翻滚技能的 CanActivateAbility 会检查该标签：攻击中只有窗口打开时才允许翻滚打断。
 */
UCLASS(meta = (DisplayName = "Dodge Cancel Window"))
class GAS_API UANS_DodgeCancelWindow : public UAnimNotifyState
{
	GENERATED_BODY()
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
	virtual FString GetNotifyName_Implementation() const override;
};
