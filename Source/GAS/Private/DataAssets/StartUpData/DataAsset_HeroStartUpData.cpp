// Fill out your copyright notice in the Description page of Project Settings.


#include "DataAssets/StartUpData/DataAsset_HeroStartUpData.h"

#include "AbilitySystem/WarriorAbilitySystemComponent.h"
#include "AbilitySystem/Abilities/WarriorGameplayAbility.h"
#include "DataAssets/StartUpData/DataAsset_StartUpDataBase.h"


void UDataAsset_HeroStartUpData::GiveToAbilitySystemComponent(UWarriorAbilitySystemComponent* InASCToGive,
	int32 ApplyLevel)
{
	Super::GiveToAbilitySystemComponent(InASCToGive, ApplyLevel);//先干完父类里的活，让父类把“授予即触发”和“输入才触发”的两张清单发完，自己再循环结构数组，把带输入标签的技能一条条补上
	for (const FWarriorHeroAbilitySet& AbilitySet : HeroStartUpAbilitySets)//将Hero身上的ASC传入，下面的InASCToGive就是给它的
	{//在AWarriorBaseCharacter中通过PossessedBy，调 InitAbilityActorInfo(this, this) 把 ASC 和 owner/avatar 绑上，并检查数据资产配了没
		//再在AWarriorHeroCharacter::PossessedBy（WarriorHeroCharacter.cpp:21）：调完 Super 后，加载 CharacterStartUpData
		if (!AbilitySet.IsValid()) continue;
		//FGameplayAbilitySpec（Ability Spec）= 某个角色拥有这个技能的那条运行时记录，是动态的
		FGameplayAbilitySpec AbilitySpec(AbilitySet.AbilityToGrant);//拿菜谱造一张卡
		AbilitySpec.SourceObject = InASCToGive->GetAvatarActor();	//这张卡属于谁（角色本体）
		AbilitySpec.Level = ApplyLevel;								//技能等级
		AbilitySpec.DynamicAbilityTags.AddTag(AbilitySet.InputTag); //给Hero的版本:贴上输入标签
		
		InASCToGive->GiveAbility(AbilitySpec);						//引擎给的 GiveAbility 需要一张 Spec，因此将Ability Spec交给ASC保存
	}
}
