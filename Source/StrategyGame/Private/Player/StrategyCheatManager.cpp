// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.



#include "Player/StrategyCheatManager.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyCheatManager)



UStrategyCheatManager::UStrategyCheatManager(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UStrategyCheatManager::AddGold(uint32 NewGold)
{
	AStrategyGameState* const MyGameState = GetWorld()->GetGameState<AStrategyGameState>();
	FPlayerData* const TeamData = (MyGameState) ? MyGameState->GetPlayerData(EStrategyTeam::Player) : NULL;

	if (TeamData)
	{
		TeamData->ResourcesAvailable += NewGold;
		TeamData->ResourcesGathered += NewGold;

		AStrategyPlayerController* MyPC = Cast<AStrategyPlayerController>(GetOuter());
		if (MyPC)
		{
			FString Str = FString::Printf(TEXT("Gold added: %d"), NewGold);
			MyPC->ClientMessage(Str);
		}
	}
}
