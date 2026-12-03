// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/ANS_InvincibleWindow.h"

#include "AbilitySystemComponent.h"
#include "AbilitySystemInterface.h"
#include "WarriorGameplayTags.h"

namespace
{
	void SetInvincibleTag(USkeletalMeshComponent* MeshComp, bool bEnable)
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
			AbilitySystemComponent->AddLooseGameplayTag(WarriorGameplayTags::Shared_Status_Invincible);
		}
		else
		{
			AbilitySystemComponent->RemoveLooseGameplayTag(WarriorGameplayTags::Shared_Status_Invincible);
		}
	}
}

void UANS_InvincibleWindow::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);
	SetInvincibleTag(MeshComp, true);
}

void UANS_InvincibleWindow::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyEnd(MeshComp, Animation, EventReference);
	SetInvincibleTag(MeshComp, false);
}

FString UANS_InvincibleWindow::GetNotifyName_Implementation() const
{
	return TEXT("Invincible Window");
}
