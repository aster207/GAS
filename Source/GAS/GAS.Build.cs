// Copyright Epic Games, Inc. All Rights Reserved.
//Build.cs:各个模块的依赖清单，决定编译此工程时头文件搜索路径有哪些、链接哪些库
using UnrealBuildTool;

public class GAS : ModuleRules
{
	public GAS(ReadOnlyTargetRules Target) : base(Target)
	{
		PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;
	
		PublicDependencyModuleNames.AddRange(new string[]
		{
			"Core", 
			"CoreUObject", 
			"Engine", 
			"InputCore", 
			"EnhancedInput",
			"GameplayTags",	//NativeGameplayTags.h定义在GamePlayTags模块中，若不加这一行，#include时会找不到文件
			"GameplayAbilities",
			"GameplayTasks",//新写的UWarriorAbilitySystemComponent派生自 UAbilitySystemComponent，而后者又继承 UGameplayTasksComponent——所以生成的虚函数需要 GameplayTasks 这个模块的库。
			"AIModule",	//AAIController 定义在 AIModule 里；只有声明了这个依赖，引擎 Intermediate 里 AIModule 的 .generated.h 目录才会进入头文件搜索路径
			"UMG",//UWarriorWidgetBase 派生自 UUserWidget，而 UUserWidget 定义在 UMG 模块里；头文件能include到不代表能链接，必须在依赖里声明
			"AnimGraphRuntime",
			"MotionWarping"//UMotionWarpingComponent / 蒙太奇 Motion Warping 通知定义在这个插件模块里
		});

		PrivateDependencyModuleNames.AddRange(new string[] {  });

		// Uncomment if you are using Slate UI
		// PrivateDependencyModuleNames.AddRange(new string[] { "Slate", "SlateCore" });
		
		// Uncomment if you are using online features
		// PrivateDependencyModuleNames.Add("OnlineSubsystem");

		// To include OnlineSubsystemSteam, add it to the plugins section in your uproject file with the Enabled attribute set to true
	}
}
