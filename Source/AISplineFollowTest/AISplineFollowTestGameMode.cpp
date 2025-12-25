// Copyright Epic Games, Inc. All Rights Reserved.

#include "AISplineFollowTestGameMode.h"
#include "AISplineFollowTestCharacter.h"
#include "UObject/ConstructorHelpers.h"

AAISplineFollowTestGameMode::AAISplineFollowTestGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
