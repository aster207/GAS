// Fill out your copyright notice in the Description page of Project Settings.


#include "AnimNotifies/ANS_RotateToTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Pawn.h"
#include "Kismet/KismetMathLibrary.h"

namespace
{
	AActor* ResolveTargetActor(AActor* Owner, FName BlackboardKey)
	{
		if (!Owner)
		{
			return nullptr;
		}

		APawn* OwnerPawn = Cast<APawn>(Owner);
		AAIController* AIController = OwnerPawn ? Cast<AAIController>(OwnerPawn->GetController()) : nullptr;
		if (!AIController)
		{
			return nullptr;
		}

		if (UBlackboardComponent* BlackboardComp = AIController->GetBlackboardComponent())
		{
			if (AActor* BlackboardTarget = Cast<AActor>(BlackboardComp->GetValueAsObject(BlackboardKey)))
			{
				return BlackboardTarget;
			}
		}

		//黑板里没取到就退回 AI 的 Focus Actor
		return AIController->GetFocusActor();
	}

	void RotateOwnerTowardTarget(AActor* Owner, AActor* Target, bool bYawOnly, float DeltaTime, float InterpSpeed)
	{
		if (!Owner || !Target)
		{
			return;
		}

		FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(Owner->GetActorLocation(), Target->GetActorLocation());
		if (bYawOnly)
		{
			LookAtRotation.Pitch = 0.f;
			LookAtRotation.Roll = 0.f;
		}

		const FRotator NewRotation = InterpSpeed > 0.f
			? FMath::RInterpTo(Owner->GetActorRotation(), LookAtRotation, DeltaTime, InterpSpeed)
			: LookAtRotation;

		Owner->SetActorRotation(NewRotation);
	}
}

void UANS_RotateToTarget::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyBegin(MeshComp, Animation, TotalDuration, EventReference);

	if (!MeshComp || !bSnapOnBegin)
	{
		return;
	}

	AActor* Owner = MeshComp->GetOwner();
	if (AActor* Target = ResolveTargetActor(Owner, TargetBlackboardKey))
	{
		//DeltaTime 传 1 秒 + 速度为 0，等价于立刻转到目标
		RotateOwnerTowardTarget(Owner, Target, bYawOnly, 1.f, 0.f);
	}
}

void UANS_RotateToTarget::NotifyTick(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation,
	float FrameDeltaTime, const FAnimNotifyEventReference& EventReference)
{
	Super::NotifyTick(MeshComp, Animation, FrameDeltaTime, EventReference);

	if (!MeshComp)
	{
		return;
	}

	AActor* Owner = MeshComp->GetOwner();
	AActor* Target = ResolveTargetActor(Owner, TargetBlackboardKey);
	if (!Owner || !Target)
	{
		return;
	}

	RotateOwnerTowardTarget(Owner, Target, bYawOnly, FrameDeltaTime, RotationInterpSpeed);

#if !UE_BUILD_SHIPPING
	if (bDrawDebugLine && Owner->GetWorld())
	{
		DrawDebugLine(Owner->GetWorld(), Owner->GetActorLocation(), Target->GetActorLocation(), FColor::Red, false, -1.f, 0, 2.f);
	}
#endif
}

FString UANS_RotateToTarget::GetNotifyName_Implementation() const
{
	return TEXT("Rotate To Target");
}
