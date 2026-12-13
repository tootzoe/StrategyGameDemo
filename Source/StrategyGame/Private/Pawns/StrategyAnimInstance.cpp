// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.



#include "Pawns/StrategyAnimInstance.h"
 #include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyAnimInstance)


UStrategyAnimInstance::UStrategyAnimInstance(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UStrategyAnimInstance::AnimNotify_Melee(UAnimNotify* Notify)
{
	// notify the pawn of the impact
	AStrategyChar* const MyChar = Cast<AStrategyChar>(TryGetPawnOwner());
	if (MyChar)
	{
		MyChar->OnMeleeImpactNotify();
	}
}
