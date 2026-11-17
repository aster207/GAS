// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Characters/WarriorBaseCharacter.h"
#include "GameplayTagContainer.h"
#include "WarriorHeroCharacter.generated.h"


class UCameraComponent;
class USpringArmComponent;
class UDataAsset_InputConfig;
struct FInputActionValue;
class UHeroCombatComponent;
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
	
public:
	AWarriorHeroCharacter();
	
	//~ Begin PawnCombatInterface Interface.
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ End PawnCombatInterface Interface.
private:
#pragma region components
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Camera",meta = (AllowPrivateAccess = true));
	USpringArmComponent* CameraBoom;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Camera",meta = (AllowPrivateAccess = true));
	UCameraComponent* FollowCamera;
	
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="Combat",meta = (AllowPrivateAccess = true));
	UHeroCombatComponent* HeroCombatComponent;
	
#pragma endregion
	
	
#pragma region Inputs
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="CharacterData",meta = (AllowPrivateAccess = true));
	UDataAsset_InputConfig* InputConfigDataAsset;
	
	void Input_Move(const FInputActionValue& InputActionValue);
	void Input_Look(const FInputActionValue& InputActionValue);
	
	void Input_AbilityInputPressed(FGameplayTag InInputTag);
	void Input_AbilityInputReleased(FGameplayTag InInputTag);
#pragma endregion
	
public:
	FORCEINLINE UHeroCombatComponent* GetHeroCombatComponent() const { return HeroCombatComponent; }
};
