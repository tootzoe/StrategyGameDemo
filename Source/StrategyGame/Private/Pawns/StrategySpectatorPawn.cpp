// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.

#include "Pawns/StrategySpectatorPawn.h"

#include "Components/SphereComponent.h"

#include "Player/StrategyPlayerController.h"
#include "Pawns/StrategyCameraComponent.h"
#include "Pawns/StrategySpectatorPawnMovement.h"
#include "EnhancedInputSubsystems.h"
#include "EnhancedInputComponent.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategySpectatorPawn)

AStrategySpectatorPawn::AStrategySpectatorPawn(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer.SetDefaultSubobjectClass<UStrategySpectatorPawnMovement>(Super::MovementComponentName))
{
	GetCollisionComponent()->SetCollisionProfileName(UCollisionProfile::NoCollision_ProfileName);
	bAddDefaultMovementBindings = false;
	StrategyCameraComponent = CreateDefaultSubobject<UStrategyCameraComponent>(TEXT("StrategyCameraComponent"));
}

void AStrategySpectatorPawn::OnMouseScrollUp()
{
	StrategyCameraComponent->OnZoomIn();
}

void AStrategySpectatorPawn::OnMouseScrollDown()
{
	StrategyCameraComponent->OnZoomOut();
}


void AStrategySpectatorPawn::SetupPlayerInputComponent(UInputComponent* inputComponent)
{
    check(inputComponent);
    #if 0
    inputComponent->BindAction("ZoomOut", IE_Pressed, this, &AStrategySpectatorPawn::OnMouseScrollUp);
    inputComponent->BindAction("ZoomIn", IE_Pressed, this, &AStrategySpectatorPawn::OnMouseScrollDown);

    inputComponent->BindAxis("MoveForward", this, &AStrategySpectatorPawn::MoveForward);
    inputComponent->BindAxis("MoveRight", this, &AStrategySpectatorPawn::MoveRight);
    #else

    UEnhancedInputComponent* inputComp = Cast<UEnhancedInputComponent>(inputComponent);
    AStrategyPlayerController* pc = GetController<AStrategyPlayerController>();
    if(inputComp && pc){
        inputComp->BindAction(pc->ActPinching, ETriggerEvent::Triggered , this, &AStrategySpectatorPawn::ActPinching_Handler);
  #if PLATFORM_DESKTOP
        inputComp->BindAction(pc->ActMouseWheel, ETriggerEvent::Triggered , this, &AStrategySpectatorPawn::ActPinching_Handler);

  #endif
    }


    #endif
}


void AStrategySpectatorPawn::MoveForward(float Val)
{
	StrategyCameraComponent->MoveForward( Val );
}


void AStrategySpectatorPawn::MoveRight(float Val)
{
	StrategyCameraComponent->MoveRight( Val );
}

UStrategyCameraComponent* AStrategySpectatorPawn::GetStrategyCameraComponent()
{
	check( StrategyCameraComponent != NULL );
	return StrategyCameraComponent;
}

void AStrategySpectatorPawn::ActPinching_Handler(const FInputActionValue &ActionValue)
{
    // UE_LOGF(LogTemp, Warning, UTF8TEXT("msg....%hs ....... %f,%f,%f,") , __func__  , ActionValue[0],ActionValue[1],ActionValue[2]);

    if( ActionValue[0] > 0 ) {
     StrategyCameraComponent->OnZoomIn() ;
    } else if( ActionValue[0] < 0 ) {
     StrategyCameraComponent->OnZoomOut();
     }

}

