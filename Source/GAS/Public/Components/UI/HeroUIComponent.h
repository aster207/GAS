// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "PawnUIComponent.h"
#include "HeroUIComponent.generated.h"


UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GAS_API UHeroUIComponent : public UPawnUIComponent
{
	GENERATED_BODY()

public:
	UHeroUIComponent();

	UPROPERTY(BlueprintAssignable)
	FOnPercentageChangedDelegate OnCurrentRageChanged;
};
