// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/WarriorBaseCharacter.h"
#include "GameplayTagContainer.h"
#include "WarriorHeroCharacter.generated.h"


class UHeroUIComponent;
class UCameraComponent;
class USpringArmComponent;
class UDataAsset_InputConfig;
struct FInputActionValue;
class UHeroCombatComponent;
class AWarriorEnemyCharacter;
/**
 *
 */
UCLASS()
class GAS_API AWarriorHeroCharacter : public AWarriorBaseCharacter
{
	GENERATED_BODY()
protected:
	//~ Begin APawn Interface. -这条函数虽复制自Character.h，但其实继承自Pawn类，因此这里记录一下真正来源
	virtual void PossessedBy(AController* NewController) override;//override：保险，假如写错签名可以直接报错，而不是用父类原装函数
	//GAS需要一个“控制器接管角色时”的触发时机，在那一刻初始化AbilitySystemComponent，而PossessedBy刚好适合
	//~ End APawn Interface.
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void BeginPlay() override;
	//~ Begin AActor Interface.
	virtual void Tick(float DeltaSeconds) override;//吸附需要逐帧插值，所以只在吸附期间临时打开Tick
	//~ End AActor Interface.

public:
	AWarriorHeroCharacter();

	//~ Begin PawnCombatInterface Interface.
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ End PawnCombatInterface Interface.

	//~ Begin IPawnUIInterface Interface.
	virtual UPawnUIComponent* GetPawnUIComponent() const override;
	virtual UHeroUIComponent* GetHeroUIComponent()const override;
	//~ End IPawnUIInterface Interface.
	/**
	 * 攻击吸附：在镜头前方扇形范围内找最近的敌人，平滑转身并贴近到攻击距离。
	 * 找到目标返回它；没找到返回 nullptr，角色保持原样。
	 */
	UFUNCTION(BlueprintCallable, Category = "Warrior|Combat")
	AActor* TrySnapToAttackTarget(float SearchRadius, float HalfAngleDegrees, float PreferredDistance, float InSnapDuration, bool bRequireLineOfSight = true);
private:
#pragma region components
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Camera",meta = (AllowPrivateAccess = true));
	USpringArmComponent* CameraBoom;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Camera",meta = (AllowPrivateAccess = true));
	UCameraComponent* FollowCamera;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Combat",meta = (AllowPrivateAccess = true));
	UHeroCombatComponent* HeroCombatComponent;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="UI",meta = (AllowPrivateAccess = true));
	UHeroUIComponent* HeroUIComponent;
	
#pragma endregion
	
	
#pragma region Inputs
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="CharacterData",meta = (AllowPrivateAccess = true));
	UDataAsset_InputConfig* InputConfigDataAsset;

	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);

	void Input_AbilityInputPressed(FGameplayTag InInputTag);
	void Input_AbilityInputReleased(FGameplayTag InInputTag);
#pragma endregion

#pragma region AttackSnap
	//在镜头前方的扇形里挑一个最近的敌人；找不到返回 nullptr
	AWarriorEnemyCharacter* FindAttackSnapTarget(float SearchRadius, float HalfAngleDegrees, bool bRequireLineOfSight) const;

	//吸附时用视线检测挡路的墙/掩体，避免穿过障碍物贴过去
	bool HasLineOfSightToAttackTarget(const AActor* Target) const;

	//每帧把角色从起点插值到落点（位置 + 朝向）
	void UpdateAttackSnap(float DeltaSeconds);

	//吸附结束：恢复"朝移动方向转身"，并精确落在终点
	void FinishAttackSnap();

	bool bIsSnapping = false;
	float SnapElapsed = 0.f;		//0 → 1 的插值进度
	float CurrentSnapDuration = 0.f;

	FVector SnapStartLocation = FVector::ZeroVector;
	FVector SnapEndLocation = FVector::ZeroVector;
	FQuat SnapStartRotation = FQuat::Identity;
	FQuat SnapEndRotation = FQuat::Identity;

	//TWeakObjectPtr：吸附途中敌人可能被销毁，弱指针能安全地知道"它没了"
	TWeakObjectPtr<AActor> SnappedTarget;

	//吸附前角色原本的自动转身设置，结束后要还回去
	bool bSavedOrientRotationToMovement = true;
#pragma endregion

public:
	FORCEINLINE UHeroCombatComponent* GetHeroCombatComponent() const { return HeroCombatComponent; }
};
