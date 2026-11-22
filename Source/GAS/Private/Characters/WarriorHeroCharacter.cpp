// Fill out your copyright notice in the Description page of Project Settings.


#include "Characters/WarriorHeroCharacter.h"
#include "Components/CapsuleComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/MovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "Components/Input/WarriorInputComponent.h"
#include "WarriorGameplayTags.h"
#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "AbilitySystem/WarriorAttributeSet.h"
#include "DataAssets/StartUpData/DataAsset_HeroStartUpData.h"
#include "Components/Combat/HeroCombatComponent.h"
#include "Characters/WarriorEnemyCharacter.h"
#include "GameFramework/Controller.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Engine/EngineTypes.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"

#include "WarriorDebugHelper.h"
#include "Components/UI/HeroUIComponent.h"


void AWarriorHeroCharacter::PossessedBy(AController* NewController)
{
	Super::PossessedBy(NewController);
	if (!CharacterStartUpData.IsNull())
	{																	//加载方式：同步，异步
		if(UDataAsset_StartUpDataBase* LoadedData = CharacterStartUpData.LoadSynchronous())
		{
			LoadedData->GiveToAbilitySystemComponent(WarriorAbilitySystemComponent);
		}   //把自己的ASC交给UDataAsset_StartUpDataBase中的GiveToAbilitySystemComponent函数来拿技能
		    //函数便逐条将技能授予进这个ASC
	}
}

void AWarriorHeroCharacter::SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent)
{
	checkf(InputConfigDataAsset,TEXT("Forgot to assign a valid data asset as input config"));
	ULocalPlayer* LocalPlayer = GetController<APlayerController>()->GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(LocalPlayer);
	check(Subsystem);
	Subsystem->AddMappingContext(InputConfigDataAsset->DefaultMappingContext,0);
	
	UWarriorInputComponent* WarriorInputComponent = CastChecked<UWarriorInputComponent>(PlayerInputComponent);
	WarriorInputComponent->BindNativeInputAction(InputConfigDataAsset,WarriorGameplayTags::InputTag_Move,
		ETriggerEvent::Triggered,this,&ThisClass::Input_Move);
	WarriorInputComponent->BindNativeInputAction(InputConfigDataAsset,WarriorGameplayTags::InputTag_Look,
		ETriggerEvent::Triggered,this,&ThisClass::Input_Look);
	WarriorInputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_Jump,
	    ETriggerEvent::Started,   this, &ThisClass::Jump);
	WarriorInputComponent->BindNativeInputAction(InputConfigDataAsset, WarriorGameplayTags::InputTag_Jump,
	    ETriggerEvent::Completed, this, &ThisClass::StopJumping);
	
	WarriorInputComponent->BindAbilityInputAction(InputConfigDataAsset,this,&ThisClass::Input_AbilityInputPressed,&ThisClass::Input_AbilityInputReleased);
	//Super::SetupPlayerInputComponent(PlayerInputComponent);
}

void AWarriorHeroCharacter::BeginPlay()
{
	Super::BeginPlay();
	//Debug::Print(TEXT("Working"));
}

AWarriorHeroCharacter::AWarriorHeroCharacter()
{
	GetCapsuleComponent()->InitCapsuleSize(30.f,85.f);//小数点前后能省略数字，省略的部分为0

	//父类把Tick关了；这里允许Tick，但默认不开启，只有吸附期间才打开，避免白白逐帧跑
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;
	
	//相当于在蓝图面板里Add一个弹簧臂，并将该弹簧臂改名为CameraBoom
	//CreateDefaultSubobject<USpringArmComponent>:模板函数，造一个USpringArmComponent对象，返回它的指针
	//CameraBoom = ...将指针存入头文件中声明的成员里，以便以后直接CameraBoom->拿到它
	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(GetRootComponent());//将弹簧臂拖（附加）到根组件下
	CameraBoom->TargetArmLength = 300.0f;
	CameraBoom->SocketOffset = FVector(0.0f, 55.0f, 65.0f);
	CameraBoom->bUsePawnControlRotation = true;
	
	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;
	
	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 400.0f, 0.0f);
	GetCharacterMovement()->MaxWalkSpeed = 500.0f;
	GetCharacterMovement()->BrakingDecelerationWalking = 2000.f;
	
	HeroCombatComponent = CreateDefaultSubobject<UHeroCombatComponent>(TEXT("HeroCombatComponent"));
	HeroUIComponent = CreateDefaultSubobject<UHeroUIComponent>(TEXT("HeroUIComponent"));
}

UPawnCombatComponent* AWarriorHeroCharacter::GetPawnCombatComponent() const
{
	return HeroCombatComponent;
}

UPawnUIComponent* AWarriorHeroCharacter::GetPawnUIComponent() const
{
	return HeroUIComponent;
}

UHeroUIComponent* AWarriorHeroCharacter::GetHeroUIComponent() const
{
	return HeroUIComponent;
}

//角色移动逻辑
void AWarriorHeroCharacter::Input_Move(const FInputActionValue& InputActionValue)
{
	const FVector2D MovementVector = InputActionValue.Get<FVector2D>();
	const FRotator MovementRotation(0.f,Controller->GetControlRotation().Yaw,0.f);
	if (MovementVector.Y != 0.f)
	{
		const FVector ForwardDirection = MovementRotation.RotateVector(FVector::ForwardVector);
		AddMovementInput(ForwardDirection,MovementVector.Y);
	}
	if (MovementVector.X != 0.f)
	{
		const FVector RightDirection = MovementRotation.RotateVector(FVector::RightVector);
		AddMovementInput(RightDirection,MovementVector.X);
	}
}

void AWarriorHeroCharacter::Input_Look(const FInputActionValue& InputActionValue)
{
	const FVector2D LookAxisVector = InputActionValue.Get<FVector2D>();
	if (LookAxisVector.X != 0.f)
	{
		AddControllerYawInput(LookAxisVector.X);
	}
	if (LookAxisVector.Y != 0.f)
	{
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

/**为了将下列输入标签(InInputTag)传递给能力系统组件ASC，需要去WarriorAbilitySystemComponent里创建两个新函数**/
void AWarriorHeroCharacter::Input_AbilityInputPressed(FGameplayTag InInputTag)
{
	WarriorAbilitySystemComponent->OnAbilityInputPressed(InInputTag);
}

void AWarriorHeroCharacter::Input_AbilityInputReleased(FGameplayTag InInputTag)
{
	WarriorAbilitySystemComponent->OnAbilityInputReleased(InInputTag);
}

//~ Begin AttackSnap
AActor* AWarriorHeroCharacter::TrySnapToAttackTarget(float SearchRadius, float HalfAngleDegrees,
	float PreferredDistance, float InSnapDuration, bool bRequireLineOfSight)
{
	AWarriorEnemyCharacter* Target = FindAttackSnapTarget(SearchRadius, HalfAngleDegrees, bRequireLineOfSight);
	if (!Target)
	{
		//身前没有目标：什么都不做，保持原来的站桩挥刀手感
		return nullptr;
	}

	SnappedTarget = Target;

	//如果上一段吸附还没播完就接了下一段，不要重新保存朝向开关——此时读到的已经是"已关闭"了
	if (!bIsSnapping)
	{
		bSavedOrientRotationToMovement = GetCharacterMovement()->bOrientRotationToMovement;
	}

	bIsSnapping = true;
	SnapElapsed = 0.f;
	CurrentSnapDuration = FMath::Max(InSnapDuration, 0.01f);//防止除零

	//吸附期间由我们接管朝向。否则"朝移动方向转身"会每帧把模型转回速度方向，转身立刻被覆盖
	GetCharacterMovement()->bOrientRotationToMovement = false;
	GetCharacterMovement()->StopMovementImmediately();

	SnapStartLocation = GetActorLocation();
	SnapStartRotation = GetActorQuat();

	//落点：站在"敌人 → 自己"这条线上、距敌人 PreferredDistance 的位置。
	//这样会保留玩家原本的攻击角度，只是把距离缩短到刀够得着
	const FVector TargetLocation = Target->GetActorLocation();
	FVector FromTargetToHero = SnapStartLocation - TargetLocation;
	FromTargetToHero.Z = 0.f;

	const float CurrentDistance = FromTargetToHero.Size();
	SnapEndLocation = SnapStartLocation;
	if (CurrentDistance > PreferredDistance + KINDA_SMALL_NUMBER)
	{
		const FVector ApproachDirection = FromTargetToHero / CurrentDistance;
		SnapEndLocation = TargetLocation + ApproachDirection * PreferredDistance;
		SnapEndLocation.Z = SnapStartLocation.Z;//只在地面上滑动，不改变高度
	}

	//结束时的朝向：从落点看向敌人；只取 Yaw，身体不仰不滚
	const FVector LookDirection = (TargetLocation - SnapEndLocation).GetSafeNormal2D();
	SnapEndRotation = LookDirection.IsNearlyZero()
		? SnapStartRotation
		: FQuat(FRotator(0.f, LookDirection.Rotation().Yaw, 0.f));

	SetActorTickEnabled(true);
	return Target;
}

AWarriorEnemyCharacter* AWarriorHeroCharacter::FindAttackSnapTarget(float SearchRadius, float HalfAngleDegrees,
	bool bRequireLineOfSight) const
{
	if (SearchRadius <= 0.f || !GetWorld())
	{
		return nullptr;
	}

	//以自己为圆心做一次球形重叠，只找 Pawn 类型的对象，再按类过滤成敌人
	TArray<TEnumAsByte<EObjectTypeQuery>> ObjectTypes;
	ObjectTypes.Add(UEngineTypes::ConvertToObjectType(ECC_Pawn));

	TArray<AActor*> IgnoredActors;
	IgnoredActors.Add(const_cast<AWarriorHeroCharacter*>(this));//把指针常量性去掉，好塞进忽略列表

	TArray<AActor*> FoundActors;
	UKismetSystemLibrary::SphereOverlapActors(
		GetWorld(),
		GetActorLocation(),
		SearchRadius,
		ObjectTypes,
		AWarriorEnemyCharacter::StaticClass(),
		IgnoredActors,
		FoundActors
	);

	//"身前"以镜头朝向为准：玩家是用鼠标瞄准的，角色静止时转镜头并不会转身，
	//如果按角色朝向判定，就会出现"敌人在屏幕正前方却吸不到"的情况
	FRotator AimRotation = GetActorRotation();
	if (const AController* OwningController = GetController())
	{
		AimRotation = OwningController->GetControlRotation();
	}
	const FVector Forward = FRotator(0.f, AimRotation.Yaw, 0.f).Vector().GetSafeNormal2D();

	//角度 → 余弦：点积 >= cos(半角) 就说明目标在身前扇形里，省掉每帧算 acos
	const float CosHalfAngle = FMath::Cos(FMath::DegreesToRadians(FMath::Clamp(HalfAngleDegrees, 0.f, 180.f)));

	AWarriorEnemyCharacter* BestTarget = nullptr;
	float BestDistanceSq = TNumericLimits<float>::Max();

	for (AActor* FoundActor : FoundActors)
	{
		AWarriorEnemyCharacter* Enemy = Cast<AWarriorEnemyCharacter>(FoundActor);
		if (!IsValid(Enemy))
		{
			continue;
		}

		//已经没血的敌人不吸附（MaxHealth 未初始化时不参与这个判断）
		if (const UWarriorAttributeSet* EnemyAttributeSet = Enemy->GetWarriorAttributeSet())
		{
			if (EnemyAttributeSet->GetMaxHealth() > 0.f && EnemyAttributeSet->GetCurrentHealth() <= 0.f)
			{
				continue;
			}
		}

		FVector ToTarget = Enemy->GetActorLocation() - GetActorLocation();
		ToTarget.Z = 0.f;//水平距离/水平朝向；忽略高度差
		const float DistanceSq = ToTarget.SizeSquared();
		if (DistanceSq <= KINDA_SMALL_NUMBER || DistanceSq >= BestDistanceSq)
		{
			continue;
		}

		if (FVector::DotProduct(Forward, ToTarget / FMath::Sqrt(DistanceSq)) < CosHalfAngle)
		{
			continue;//不在身前扇形里（比如身后的敌人不吸）
		}

		if (bRequireLineOfSight && !HasLineOfSightToAttackTarget(Enemy))
		{
			continue;
		}

		BestDistanceSq = DistanceSq;
		BestTarget = Enemy;//后面的候选必须更近才能顶替它
	}

	return BestTarget;
}

bool AWarriorHeroCharacter::HasLineOfSightToAttackTarget(const AActor* Target) const
{
	if (!Target)
	{
		return false;
	}

	//从胸口高度往敌人胸口连线：中间有墙/掩体就说明不能穿过去吸附
	const FVector Start = GetActorLocation() + FVector(0.f, 0.f, 50.f);
	const FVector End = Target->GetActorLocation() + FVector(0.f, 0.f, 50.f);

	FHitResult Hit;
	FCollisionQueryParams QueryParams(TEXT("AttackSnapLineOfSight"), false, this);

	//武器是挂在角色身上的独立Actor，不是角色本身：不忽略的话，自己的刀会挡住自己的视线
	TArray<AActor*> AttachedActors;
	GetAttachedActors(AttachedActors);
	for (AActor* AttachedActor : AttachedActors)
	{
		QueryParams.AddIgnoredActor(AttachedActor);
	}

	//敌人和它身上的武器也不算遮挡
	QueryParams.AddIgnoredActor(Target);
	Target->GetAttachedActors(AttachedActors);
	for (AActor* AttachedActor : AttachedActors)
	{
		QueryParams.AddIgnoredActor(AttachedActor);
	}

	return !GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, QueryParams);
}

void AWarriorHeroCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (bIsSnapping)
	{
		UpdateAttackSnap(DeltaSeconds);
	}
}

void AWarriorHeroCharacter::UpdateAttackSnap(float DeltaSeconds)
{
	//敌人吸附途中被销毁了：直接收尾，别让角色继续滑
	if (!SnappedTarget.IsValid())
	{
		FinishAttackSnap();
		return;
	}

	SnapElapsed += DeltaSeconds;
	const float RawAlpha = FMath::Clamp(SnapElapsed / CurrentSnapDuration, 0.f, 1.f);
	//smoothstep：两端速度为 0、中间快，起步和急停都不会有突兀感
	const float MoveAlpha = RawAlpha * RawAlpha * (3.f - 2.f * RawAlpha);

	//转身比滑步更早完成：在总时长的前 40% 就转到位，保证刀挥出去时脸已经朝准目标
	const float TurnAlphaRaw = FMath::Clamp(RawAlpha / 0.4f, 0.f, 1.f);
	const float TurnAlpha = TurnAlphaRaw * TurnAlphaRaw * (3.f - 2.f * TurnAlphaRaw);

	//插值期间压住玩家的水平输入：不然移动速度会和吸附方向打架，滑起来一顿一顿的
	FVector Velocity = GetCharacterMovement()->Velocity;
	Velocity.X = 0.f;
	Velocity.Y = 0.f;
	GetCharacterMovement()->Velocity = Velocity;

	//bSweep=true：贴着墙滑时会被胶囊挡住，不会穿墙
	SetActorLocation(FMath::Lerp(SnapStartLocation, SnapEndLocation, MoveAlpha), true);
	//旋转用四元数 Slerp，Yaw 从 -179° 转到 179° 时也会走最短的那一边
	SetActorRotation(FQuat::Slerp(SnapStartRotation, SnapEndRotation, TurnAlpha));

	if (RawAlpha >= 1.f)
	{
		FinishAttackSnap();
	}
}

void AWarriorHeroCharacter::FinishAttackSnap()
{
	bIsSnapping = false;
	SnappedTarget.Reset();

	//精确落到终点，收回临时接管的朝向
	SetActorLocation(SnapEndLocation, true);
	SetActorRotation(SnapEndRotation);
	GetCharacterMovement()->bOrientRotationToMovement = bSavedOrientRotationToMovement;

	SetActorTickEnabled(false);
}
//~ End AttackSnap
