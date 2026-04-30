// Copyright Epic Games, Inc. All Rights Reserved.

#include "UnrealSessionGameMode.h"
#include "UnrealSessionCharacter.h"
#include "UObject/ConstructorHelpers.h"

AUnrealSessionGameMode::AUnrealSessionGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
}
