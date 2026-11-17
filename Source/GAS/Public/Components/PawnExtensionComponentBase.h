// Fill out your copyright notice in the Description page of Project Settings.
//挂在Pawn上的组件的通用基类
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "PawnExtensionComponentBase.generated.h"

							//meta=(BlueprintSpawnableComponent):在蓝图里点击Add Component时能搜索到它
UCLASS( ClassGroup=(Custom), meta=(BlueprintSpawnableComponent) )
class GAS_API UPawnExtensionComponentBase : public UActorComponent
{
	GENERATED_BODY()
protected://这些函数只有自己和子类能调用，别人不行
	template <class T>//template <class T> + static_assert：C++泛型，表示“带一个类型插槽的函数”
	T* GetOwningPawn() const
	{	//TPointerIsConvertibleFromTo<T,APawn>::Value——询问编辑器能否将T*指针自动转为APawn*，将返回的布尔值存入Value（1能0不能）
		static_assert(TPointerIsConvertibleFromTo<T,APawn>::Value,"'T' Template Parameter to GetPawn must be derived from APawn");
		//static_assert:编译期检查，如果传进来的 T 不是 Pawn 的子类（即组件没挂在Pawn及其子类上），编译就失败（因为子类指针能自动转为父类指针，反之则不行），轮不到运行时报错
		//static_assert(条件, 报错文字) 的规则:条件为1，什么都不发生，正常编译；条件为0，编译失败，并将后面的报错信息输出
		return CastChecked<T>(GetOwner());//GetOwner:UE内置函数，返回拥有这个组件的Actor（挂谁身上就返回那个AWarriorBaseCharacter）
		//CastChecked<T>：将其转换为T类型，类似蓝图cast
	}
	APawn* GetOwningPawn() const//不指定类型，要求返回最通用的APawn*
	{
		return GetOwningPawn<APawn>();
	}
	template <class T>
	T* GetOwningController() const
	{
		static_assert(TPointerIsConvertibleFromTo<T,AController>::Value,"'T' Template Parameter to GetController must be derived from AController");
		return GetOwningPawn<APawn>()->GetController<T>();
	}
	
};
