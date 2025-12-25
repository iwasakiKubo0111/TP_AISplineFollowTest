// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "MyAIController.generated.h"

/**
 * 
 */
UCLASS()
class AISPLINEFOLLOWTEST_API AMyAIController : public AAIController
{
	GENERATED_BODY()
	
	virtual void BeginPlay() override;
	void StartMove();

	FTimerHandle DelayTimerHandle;
};
