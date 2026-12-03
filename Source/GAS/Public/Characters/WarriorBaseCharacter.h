// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"	//【UE的核心最小工具集，包括FString、TArray、TMap、UObject等基础类型】
#include "GameFramework/Character.h"	//第10行要继承ACharacter，先让编辑器认识这个类型
#include "AbilitySystemInterface.h"
#include "Interfaces/PawnCombatInterface.h"
#include "Interfaces/PawnUIInterface.h"
#include "WarriorBaseCharacter.generated.h"	//硬性规则，必须放最后，UHT会根据UCLASS（）生成反射代码

class UWarriorAttributeSet;
class UWarriorAbilitySystemComponent;
class UDataAsset_StartUpDataBase;
class UMotionWarpingComponent;
UCLASS()	//反射类，让引擎能看到这个类
class GAS_API AWarriorBaseCharacter : public ACharacter,public IAbilitySystemInterface,public IPawnCombatInterface,public IPawnUIInterface
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AWarriorBaseCharacter();
	//~ Begin IAbilitySystemInterface Interface.
	virtual UAbilitySystemComponent* GetAbilitySystemComponent() const;
	//~ End IAbilitySystemInterface Interface.
	
	//~ Begin PawnCombatInterface Interface.
	virtual UPawnCombatComponent* GetPawnCombatComponent() const override;
	//~ End PawnCombatInterface Interface.
	
	//~ Begin IPawnUIInterface Interface.
	virtual UPawnUIComponent* GetPawnUIComponent() const override;
	//~ End IPawnUIInterface Interface.
protected:
	//~ Begin APawn Interface. -这条函数虽复制自Character.h，但其实继承自Pawn类，因此这里记录一下真正来源
	virtual void PossessedBy(AController* NewController) override;//override：保险，假如写错签名可以直接报错，而不是用父类原装函数
	//GAS需要一个“控制器接管角色时”的触发时机，在那一刻初始化AbilitySystemComponent，而PossessedBy刚好适合
	//~ End APawn Interface.
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="AbilitySystem")
	UWarriorAbilitySystemComponent* WarriorAbilitySystemComponent;
	//UE推荐写成智能指针:TObjectPtr<UWarriorAbilitySystemComponent> WarriorAbilitySystemComponent;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="AbilitySystem")
	UWarriorAttributeSet* WarriorAttributeSet;
	//MotionWarpingComponent：记录"攻击/位移目标"（Warp Target），蒙太奇里的 Motion Warping 通知会读取它来做朝向/位移修正
	//放在基类上：英雄（翻滚、特殊攻击）和敌人都能共用同一套蒙太奇运动修正
	UPROPERTY(VisibleAnywhere,BlueprintReadOnly,Category="MotionWarping")
	UMotionWarpingComponent* MotionWarpingComponent;

	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,Category="CharacterData");
	TSoftObjectPtr<UDataAsset_StartUpDataBase> CharacterStartUpData;
public:
	FORCEINLINE UWarriorAbilitySystemComponent* GetWarriorAbilitySystemComponent() const { return WarriorAbilitySystemComponent; }
	FORCEINLINE UWarriorAttributeSet* GetWarriorAttributeSet() const { return WarriorAttributeSet; }
	FORCEINLINE UMotionWarpingComponent* GetMotionWarpingComponent() const { return MotionWarpingComponent; }
};
