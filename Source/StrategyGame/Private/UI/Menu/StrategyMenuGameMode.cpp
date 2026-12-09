// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.


#include "Menu/StrategyMenuGameMode.h"
//#include "StrategyGame.h"

#include "Menu/StrategyMenuPlayerController.h"
#include "Menu/StrategyMenuHUD.h"
#include "Pawns/StrategySpectatorPawn.h"

AStrategyMenuGameMode::AStrategyMenuGameMode(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	//setup our custom PC and HUD
	PlayerControllerClass = AStrategyMenuPlayerController::StaticClass();
	HUDClass = AStrategyMenuHUD::StaticClass();
	SpectatorClass = AStrategySpectatorPawn::StaticClass();
}

APawn* AStrategyMenuGameMode::SpawnDefaultPawnFor_Implementation(AController* NewPlayer, class AActor* StartSpot)
{
	return NULL;
}

