#pragma once

namespace Debug
{
	static void Print(const FString& Msg,const FColor& Color = FColor::MakeRandomColor(),int32 InKey = -1)
	{	//自由函数定义在头文件里若不加static，每个include它的CPP都将生成一份外部链接定义
		//加static给它内部链接，每个.CPP拿到自己私有的一份副本，链接器看不见，不冲突
		//const+&:UE代码习惯，对于只读的数据优先用const限制内部修改，
		//用&引用来拿数据，不拷贝对象，函数内直接操作外面原始对象
		if (GEngine)
		{	//GEngine:全局裸指针，指向引擎实例UEngine*，引擎跑起来后自动赋值
			GEngine->AddOnScreenDebugMessage(InKey,7.f,Color,Msg);
			
			UE_LOG(LogTemp,Warning,TEXT("%s"),*Msg);
		}
	}
	static void Print(const FString& FloatTitle,float FloatValueToPrint,int32 Inkey = -1,const FColor& Color = FColor::MakeRandomColor())
	{
		if (GEngine)
		{
			const FString FinalMsg = FloatTitle + TEXT(":") + FString::SanitizeFloat(FloatValueToPrint);
			
			GEngine->AddOnScreenDebugMessage(Inkey,7.f,Color,FinalMsg);
			
			UE_LOG(LogTemp,Warning,TEXT("%s"),*FinalMsg);
		}
	}
}