// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "P13GameMode.generated.h"

/**
 *  Simple GameMode for a third person game
 */
UCLASS(abstract)
class AP13GameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	
	/** Constructor */
	AP13GameMode();
};



