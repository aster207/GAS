// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "EnhancedInputComponent.h"
#include "DataAssets/Input/DataAsset_InputConfig.h"
#include "WarriorInputComponent.generated.h"

/**
 * 
 */
UCLASS()
class GAS_API UWarriorInputComponent : public UEnhancedInputComponent
{
	GENERATED_BODY()
public:
	template<class UserObject, typename CallbackFunc>
	void BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig,const FGameplayTag& InInputTag,ETriggerEvent TriggerEvent,UserObject* ContextObject,CallbackFunc Func);

	template<class UserObject, typename CallbackFunc>
	void BindAbilityInputAction(const UDataAsset_InputConfig* InInputConfig,UserObject* ContextObject,CallbackFunc InputPressedFunc,CallbackFunc InputReleasedFunc);
};

template <class UserObject, typename CallbackFunc>
inline void UWarriorInputComponent::BindNativeInputAction(const UDataAsset_InputConfig* InInputConfig,
	const FGameplayTag& InInputTag, ETriggerEvent TriggerEvent, UserObject* ContextObject, CallbackFunc Func)
{
	checkf(InInputConfig,TEXT("Input Config数据表为空，无法完成绑定！"))
	if(UInputAction* FoundAction = InInputConfig->FindNativeInputActionByTag(InInputTag))
	{
		BindAction(FoundAction,TriggerEvent,ContextObject,Func);
	}
}

template <class UserObject, typename CallbackFunc>
inline void UWarriorInputComponent::BindAbilityInputAction(
	const UDataAsset_InputConfig* InInputConfig,//1.数据表
	UserObject* ContextObject,					//2.UserObject:模板参数，处理函数挂在哪个对象上
	CallbackFunc InputPressedFunc,				//3.CallBackFunc:模板参数，按下的处理函数
	CallbackFunc InputReleasedFunc)				//4.松开的处理函数
{
	checkf(InInputConfig,TEXT("Input Config数据表为空，无法完成绑定！"))
	//一旦通过检查(Input Config里有非空数据表)，就开始循环访问能力数据表
	for (const FWarriorInputActionConfig& AbilityInputActionConfig : InInputConfig->AbilityInputActions)
	{
		if (!AbilityInputActionConfig.IsValid()) continue;//跳过没填完整的行
		BindAction(
			AbilityInputActionConfig.InputAction,//这一行填动作
			ETriggerEvent::Started,				 //按下的那一刻
			ContextObject,						 //挂到谁身上
			InputPressedFunc,					 //按下时调用它
			AbilityInputActionConfig.InputTag);  //额外带上这个标签，用这个tag区分是哪个技能
		
		BindAction(AbilityInputActionConfig.InputAction,ETriggerEvent::Completed,ContextObject,InputReleasedFunc,AbilityInputActionConfig.InputTag);
	}
}
