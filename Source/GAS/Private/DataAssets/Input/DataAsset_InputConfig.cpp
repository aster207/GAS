// Fill out your copyright notice in the Description page of Project Settings.
//【负责查表】

#include "DataAssets/Input/DataAsset_InputConfig.h"

UInputAction* UDataAsset_InputConfig::FindNativeInputActionByTag(const FGameplayTag& InInputTag) const
{	//从头到尾遍历NativeInputActions的每个元素
	for (const FWarriorInputActionConfig& InputActionConfig:NativeInputActions)
	{
		if (InputActionConfig.InputTag == InInputTag && InputActionConfig.InputAction)
		{
			return InputActionConfig.InputAction;
		}
	}
	return nullptr;
}
