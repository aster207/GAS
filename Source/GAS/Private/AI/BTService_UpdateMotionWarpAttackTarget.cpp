// Fill out your copyright notice in the Description page of Project Settings.


#include "AI/BTService_UpdateMotionWarpAttackTarget.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "BehaviorTree/BlackboardData.h"
#include "Kismet/KismetMathLibrary.h"
#include "MotionWarpingComponent.h"

UBTService_UpdateMotionWarpAttackTarget::UBTService_UpdateMotionWarpAttackTarget()
{
	NodeName = TEXT("Update Motion Warp Attack Target");
	INIT_SERVICE_NODE_NOTIFY_FLAGS();
	//Interval = 0：每帧 Tick，玩家移动时 Warp 目标也能跟着刷新
	Interval = 0.f;
	RandomDeviation = 0.f;
	WarpTargetName = TEXT("AttackTarget");

	InTargetActorKey.AddObjectFilter(this, GET_MEMBER_NAME_CHECKED(ThisClass, InTargetActorKey), AActor::StaticClass());
}

void UBTService_UpdateMotionWarpAttackTarget::InitializeFromAsset(UBehaviorTree& Asset)
{
	Super::InitializeFromAsset(Asset);

	if (UBlackboardData* BBAsset = GetBlackboardAsset())
	{
		InTargetActorKey.ResolveSelectedKey(*BBAsset);
	}
}

FString UBTService_UpdateMotionWarpAttackTarget::GetStaticDescription() const
{
	return FString::Printf(TEXT("Update warp target '%s' from %s key %s"),
		*WarpTargetName.ToString(),
		*GetStaticServiceDescription(),
		*InTargetActorKey.SelectedKeyName.ToString());
}

void UBTService_UpdateMotionWarpAttackTarget::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	UBlackboardComponent* BlackboardComp = OwnerComp.GetBlackboardComponent();
	if (!BlackboardComp)
	{
		return;
	}

	AActor* TargetActor = Cast<AActor>(BlackboardComp->GetValueAsObject(InTargetActorKey.SelectedKeyName));
	APawn* OwningPawn = OwnerComp.GetAIOwner() ? OwnerComp.GetAIOwner()->GetPawn() : nullptr;
	if (!TargetActor || !OwningPawn)
	{
		return;
	}

	UMotionWarpingComponent* MotionWarpingComp = OwningPawn->FindComponentByClass<UMotionWarpingComponent>();
	if (!MotionWarpingComp)
	{
		return;
	}

	//位置用玩家本身的位置；朝向用"从敌人看向玩家"的 Yaw，保证攻击时正面朝向玩家
	const FVector TargetLocation = TargetActor->GetActorLocation();
	const FRotator LookAtRotation = UKismetMathLibrary::FindLookAtRotation(OwningPawn->GetActorLocation(), TargetLocation);
	const FRotator TargetRotation(0.f, LookAtRotation.Yaw, 0.f);

	MotionWarpingComp->AddOrUpdateWarpTargetFromLocationAndRotation(WarpTargetName, TargetLocation, TargetRotation);
}
