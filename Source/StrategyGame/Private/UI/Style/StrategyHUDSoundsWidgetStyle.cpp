// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.


#include "StrategyHUDSoundsWidgetStyle.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyHUDSoundsWidgetStyle)


FStrategyHUDSoundsStyle::FStrategyHUDSoundsStyle()
{
}

FStrategyHUDSoundsStyle::~FStrategyHUDSoundsStyle()
{
}

const FName FStrategyHUDSoundsStyle::TypeName(TEXT("FStrategyHUDSoundsStyle"));

const FStrategyHUDSoundsStyle& FStrategyHUDSoundsStyle::GetDefault()
{
	static FStrategyHUDSoundsStyle Default;
	return Default;
}

void FStrategyHUDSoundsStyle::GetResources(TArray<const FSlateBrush*>& OutBrushes) const
{
}


UStrategyHUDSoundsWidgetStyle::UStrategyHUDSoundsWidgetStyle( const FObjectInitializer& ObjectInitializer )
	: Super(ObjectInitializer)
{
	
}
