// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.


#include "StrategyHUDWidgetStyle.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyHUDWidgetStyle)


FStrategyHUDStyle::FStrategyHUDStyle()
{
}

FStrategyHUDStyle::~FStrategyHUDStyle()
{
}

const FName FStrategyHUDStyle::TypeName(TEXT("FStrategyHUDStyle"));

const FStrategyHUDStyle& FStrategyHUDStyle::GetDefault()
{
	static FStrategyHUDStyle Default;
	return Default;
}

void FStrategyHUDStyle::GetResources(TArray<const FSlateBrush*>& OutBrushes) const
{
	OutBrushes.Add(&ResourcesBackgroundBrush);
	OutBrushes.Add(&ResourcesImage);
	OutBrushes.Add(&MinimapFrameBrush);
	OutBrushes.Add(&VictoryImage);
	OutBrushes.Add(&DefeatImage);
}


UStrategyHUDWidgetStyle::UStrategyHUDWidgetStyle( const FObjectInitializer& ObjectInitializer )
	: Super(ObjectInitializer)
{
	
}
