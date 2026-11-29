// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "GenericTeamAgentInterface.h"
#include "WarriorHeroController.generated.h"

/**
 * 
 */
UCLASS()
class GAS_API AWarriorHeroController : public APlayerController,public IGenericTeamAgentInterface
{
	GENERATED_BODY()
public:
	AWarriorHeroController();
	//~Begin IGenericSystemInterface Interface
	virtual FGenericTeamId GetGenericTeamId() const override;
	//~End IGenericSystemInterface Interface
private:
	FGenericTeamId HeroTeamID;
};
