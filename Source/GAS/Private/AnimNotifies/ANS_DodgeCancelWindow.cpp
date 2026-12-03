// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/ANS_DodgeCancelWindow.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "WarriorGameplayTags.h"

namespace
{
	void SetDodgeCancelWindowTag(USkeletalMeshComponent* MeshComp, bool bEnable)
	{
		if (!MeshComp)
		{
			return;
		}

		AActor* Owner = MeshComp->GetOwner();
		IAbilitySystemInterface* AbilityInterface = Cast<IAbilitySystemInterface>(Owner);
		if (!AbilityInterface)
		{
			return;
		}

		UAbilitySystemComponent* AbilitySystemComponent = AbilityInterface->GetAbilitySystemComponent();
		if (!AbilitySystemComponent)
		{
			return;
		}

		if (bEnable)
		{
			AbilitySystemComponent->AddLooseGameplayTag(WarriorGameplayTags::Player_Status_DodgeCancelWindow);
		}
		else
		{
			AbilitySystemComponent->RemoveLooseGameplayTag(WarriorGameplayTags::Player_Status_DodgeCancelWindow);
		}
	}
}

void UANS_DodgeCancelWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	SetDodgeCancelWindowTag(MeshComp, true);
}

void UANS_DodgeCancelWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	SetDodgeCancelWindowTag(MeshComp, false);
}

FString UANS_DodgeCancelWindow::GetNotifyName_Implementation() const
{
	return TEXT("Dodge Cancel Window");
}
