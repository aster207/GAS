// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "ANS_ComboWindow.generated.h"

/**
 * 连段"可打断窗口"：放在攻击蒙太奇里，从命中帧一直拉到（接近）结尾。
 * 进入窗口时向 GAS 广播 Player.Event.ComboWindow（Magnitude=1），离开时广播（Magnitude=0）。
 * 攻击技能监听这个事件，窗口打开期间若收到输入就打断当前蒙太奇、接下一段，实现无后摇。
 */
UCLASS(meta = (DisplayName = "Combo Window"))
class GAS_API UANS_ComboWindow : public UAnimNotifyState
{
	GENERATED_BODY()
public:
	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};
