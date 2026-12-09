// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.




#include "AI/StrategyAIAction.h"


#include "AI/StrategyAIController.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyAIAction)


UStrategyAIAction::UStrategyAIAction(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
	, bIsExecuted(false)
{
}

bool UStrategyAIAction::Tick(float DeltaTime) 
{ 
	return false; 
}

bool UStrategyAIAction::ShouldActivate() const 
{ 
	return false; 
}

void UStrategyAIAction::Abort() 
{
	bIsExecuted = false; 
}

bool UStrategyAIAction::IsSafeToAbort() const 
{ 
	return true; 
}

void UStrategyAIAction::Activate()
{ 		
	bIsExecuted = true; 
}

void UStrategyAIAction::SetController(AStrategyAIController* InOwner)
{ 
	MyAIController = InOwner; 
}
