// Fill out your copyright notice in the Description page of Project Settings.
//此命名空间用来将标签名从字符串变成C++变量，并在程序启动时把他们注册进标签系统
#pragma once
#include "NativeGameplayTags.h"

namespace WarriorGameplayTags
{
	/** Input Tags 输入标签 **/
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Move);	//宏
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Look);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Jump);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_EquipSword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_UnequipSword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_LightAttack_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_HeavyAttack_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Roll);

	/** Player Tags 玩家标签 **/
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Attack);//父标签：用于匹配所有攻击类技能（轻/重击）
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Equip_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Unequip_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Attack_Light_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Attack_Heavy_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_HitPause);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Ability_Roll);
	
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Weapon_Sword);
	
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Event_Equip_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Event_Unequip_Sword);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Event_HitPause);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Event_ComboWindow);
	
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Status_JumpToFinisher);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Status_Rolling);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_Status_DodgeCancelWindow);//攻击蒙太奇里由通知窗口授予，窗口内允许用翻滚打断攻击

	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_SetByCaller_AttackType_Light);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Player_SetByCaller_AttackType_Heavy);
	
	/** Enemy Tags 敌人标签 **/
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Ability_Melee);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Ability_Ranged);
	
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Weapon);
	
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Status_Strafing);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Enemy_Status_UnderAttack);
	
	/**Shared Tags 玩家和敌人共享标签**/
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Ability_HitReact);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Ability_Death);
	
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Event_MeleeHit);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Event_HitReact);
	
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_SetByCaller_BaseDamage);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Status_Dead);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Status_Invincible);//翻滚无敌帧：拥有此标签时伤害结算直接跳过

	//受击方向标签：由 ComputeHitReactDirectionTag 根据攻击者相对方位计算，受击技能用它选蒙太奇
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Status_HitReact_Front);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Status_HitReact_Left);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Status_HitReact_Right);
	GAS_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(Shared_Status_HitReact_Back);
}