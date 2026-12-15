// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.


#if 0

#include "AI/StrategyAISensingComponent.h"


#include "Engine/World.h"
#include "Engine/PawnIterator.h"

#include "StrategyGame/Public/StrategyGameMode.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyAISensingComponent)

UStrategyAISensingComponent::UStrategyAISensingComponent(const FObjectInitializer& ObjectInitializer) 
	: Super(ObjectInitializer)
{
	SensingInterval = 0.2f;
	SightRadius = 2200.0f;
	SetPeripheralVisionAngle(180.0f);
	bOnlySensePlayers = false;
	bHearNoises = false;
	bSeePawns = true;
}

void UStrategyAISensingComponent::InitializeComponent()
{
	Super::InitializeComponent();
	// set custom data from config file
	SightRadius = SightDistance;
}

bool UStrategyAISensingComponent::ShouldCheckVisibilityOf(APawn *Pawn) const
{
	AStrategyChar* const TestChar = Cast<AStrategyChar>(Pawn);
    return   TestChar != nullptr && !TestChar->IsHidden() && TestChar->GetHealth() > 0 && AStrategyGameMode::OnEnemyTeam(Pawn, GetOwner());
}

bool UStrategyAISensingComponent::CanSenseAnything() const
{
	return SightRadius > 0.0f;
}

void UStrategyAISensingComponent::UpdateAISensing()
{

    UE_LOGF(LogTemp, Warning, UTF8TEXT("tootzoe msg....%hs") , __func__);




	const AActor* const Owner = GetOwner();
	if (!IsValid(Owner) || (Owner->GetWorld() == NULL))
	{
		// Cannot sense without a valid owner in the world.
		return;
    }

    for (TActorIterator<APawn> Iterator  ( Owner->GetWorld()  )  ; Iterator; ++Iterator)
    {
        AStrategyChar* const TestChar = Cast<AStrategyChar>(*Iterator);
        if (!IsSensorActor(TestChar) && ShouldCheckVisibilityOf(TestChar))
        {
            if (CouldSeePawn(TestChar, true))
            {
              UE_LOGF(LogTemp, Warning, UTF8TEXT("tootzoe add target......%hs") , __func__);


                KnownTargets.AddUnique(TestChar);
            }
        }
    }

	for (int32 i = KnownTargets.Num() - 1; i >= 0; i--)
	{
		const AStrategyChar* TestChar = Cast<AStrategyChar>(KnownTargets[i].Get());
		if (TestChar == NULL)
		{
			KnownTargets.RemoveAt(i);
		}
	}
}
#endif