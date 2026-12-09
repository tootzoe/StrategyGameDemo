// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.

#include "StrategyMenuWidgetStyle.h"


#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyMenuWidgetStyle)


FStrategyMenuStyle::FStrategyMenuStyle()
{
}

FStrategyMenuStyle::~FStrategyMenuStyle()
{
}

const FName FStrategyMenuStyle::TypeName(TEXT("FStrategyMenuStyle"));

const FStrategyMenuStyle& FStrategyMenuStyle::GetDefault()
{
	static FStrategyMenuStyle Default;
	return Default;
}

void FStrategyMenuStyle::GetResources(TArray<const FSlateBrush*>& OutBrushes) const
{
	OutBrushes.Add(&BackgroundBrush);
	OutBrushes.Add(&TileBackgroundBrush);
	OutBrushes.Add(&PopupBackgroundBrush);
	OutBrushes.Add(&TopDecoration);
	OutBrushes.Add(&LeftDecoration);
	OutBrushes.Add(&RightDecoration);
}


UStrategyMenuWidgetStyle::UStrategyMenuWidgetStyle( const FObjectInitializer& ObjectInitializer )
	: Super(ObjectInitializer)
{
	
}
