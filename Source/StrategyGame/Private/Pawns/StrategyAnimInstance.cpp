// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.



#include "Pawns/StrategyAnimInstance.h"
 #include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyAnimInstance)


UStrategyAnimInstance::UStrategyAnimInstance(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UStrategyAnimInstance::AnimNotify_Melee(UAnimNotify* Notify)
{
UE_LOGF(LogTemp, Warning, UTF8TEXT("msg....%hs") , __func__);
	// notify the pawn of the impact
	AStrategyChar* const MyChar = Cast<AStrategyChar>(TryGetPawnOwner());
	if (MyChar)
	{
		MyChar->OnMeleeImpactNotify();
	}
}

void UStrategyAnimInstance::AnimNotify_TootTest(UAnimNotify *Notify)
{
    UE_LOGF(LogTemp, Warning, UTF8TEXT("msg....%hs") , __func__);


    AStrategyChar* const MyChar = Cast<AStrategyChar>(TryGetPawnOwner());
    if (MyChar)
    {
        MyChar->OnMeleeImpactNotify();
    }

}
