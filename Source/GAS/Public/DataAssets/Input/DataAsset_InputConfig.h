// Fill out your copyright notice in the Description page of Project Settings.
//【此头文件负责在项目里建立一张表，对应的cpp负责查表】
#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Engine/DataAsset.h"
#include "DataAsset_InputConfig.generated.h"

class UInputAction;	//前向声明，这样不用把整个InputAction.h给include进来
class UInputMappingContext;

USTRUCT(BlueprintType)
struct FWarriorInputActionConfig
{
	GENERATED_BODY()
	
public:
	//反射宏(以U开头)，用来暴露给UHT，让蓝图内可见
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,meta=(Categories="InputTag"))
	FGameplayTag InputTag;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	UInputAction* InputAction;
	
	bool IsValid()const//合法性辅助函数，用于检查一条表项(一行)是否有填写完整
	{			//const:承诺此函数不会修改结构体本身（只读）
		/**条件:既要有有效的 InputTag，也要有非空的 InputAction 指针**/
		return InputTag.IsValid() && InputAction;
		//此处调用的是FGameplayTag自己的IsValid()，不是这个结构体的
		//InputAction为UInputAction*指针，指针放在布尔判断里时，空指针返回false，非空返回true
		//由于此表由美术/策划在编辑器里手动填，假如手误少填了东西能及时弥补，防止因遇到空指针崩溃
		//且以后如果要改合法性定义，只需在这一处改，很方便
	}
};
/**
 * 
 */
UCLASS()
class GAS_API UDataAsset_InputConfig : public UDataAsset
{
	GENERATED_BODY()
	
public:
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly)
	UInputMappingContext* DefaultMappingContext;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,meta=(TitleProperty="InputTag"))//将此输入操作的名称作为数组内行的名称
	TArray<FWarriorInputActionConfig> NativeInputActions;
	
	//参数上的const:承诺不改参数， 尾部的const:承诺不改调用它的那个对象(this指向的对象)，即对调用此函数的对象只读
	UInputAction* FindNativeInputActionByTag(const FGameplayTag& InInputTag)const;
	
	UPROPERTY(EditDefaultsOnly,BlueprintReadOnly,meta=(TitleProperty="InputTag"))//将此输入操作的名称作为数组内行的名称
	TArray<FWarriorInputActionConfig> AbilityInputActions;
};
