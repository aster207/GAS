// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/ANS_ComboWindow.h"
#include "AbilitySystemInterface.h"
#include "AbilitySystemComponent.h"
#include "Abilities/GameplayAbilityTypes.h"
#include "WarriorGameplayTags.h"

namespace
{
	//向拥有此骨骼网格体的角色身上的 ASC 广播"可打断窗口"事件，Magnitude=1 表示窗口打开，0 表示关闭
	void SendComboWindowEvent(USkeletalMeshComponent* MeshComp, float Magnitude)
	{
		if (!MeshComp)
		{
			return;
		}
		AActor* Owner = MeshComp->GetOwner();
		if (IAbilitySystemInterface* AbilityInterface = Cast<IAbilitySystemInterface>(Owner))
		{
			if (UAbilitySystemComponent* ASC = AbilityInterface->GetAbilitySystemComponent())
			{
				FGameplayEventData Payload;
				Payload.EventMagnitude = Magnitude;
				ASC->HandleGameplayEvent(WarriorGameplayTags::Player_Event_ComboWindow, &Payload);
			}
		}
	}
}

void UANS_ComboWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	SendComboWindowEvent(MeshComp, 1.f);
}

void UANS_ComboWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	SendComboWindowEvent(MeshComp, 0.f);
}
