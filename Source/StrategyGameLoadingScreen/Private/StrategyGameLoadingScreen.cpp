// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.

#include "StrategyGameLoadingScreen.h"

#include "SlateBasics.h"
#include "SlateExtras.h"
#include "MoviePlayer.h"
#include "Widgets/Images/SThrobber.h"
#include "Slate/DeferredCleanupSlateBrush.h"
#include "Engine/Texture2D.h"

//#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyGameLoadingScreen)


// This module must be loaded "PreLoadingScreen" in the .uproject file, otherwise it will not hook in time!
#if 0
// struct FStrategyGameLoadingScreenBrush : public FSlateDynamicImageBrush, public FGCObject
struct FStrategyGameLoadingScreenBrush : public FDeferredCleanupSlateBrush, public FGCObject
{
    FStrategyGameLoadingScreenBrush( const FName InTextureName, const FVector2f& InImageSize )
      //  : FDeferredCleanupSlateBrush( InTextureName, InImageSize )
	{
        auto ResourceObject1 = LoadObject<UObject>( NULL, *InTextureName.ToString() );
        SetResourceObject(ResourceObject1);

	}

    virtual FString GetReferencerName() const override { return TEXT("StrategyGameLoadingScreenBrush");}

	virtual void AddReferencedObjects(FReferenceCollector& Collector)
	{
        if( GetResourceObject() )
		{
           TObjectPtr<  UObject> tmpPt(GetResourceObject());
            Collector.AddReferencedObject (  tmpPt       );

		}
	}
};
#endif
class SStrategyLoadingScreen : public SCompoundWidget
{
public:
	SLATE_BEGIN_ARGS(SStrategyLoadingScreen) {}
	SLATE_END_ARGS()

	
	void Construct(const FArguments& InArgs)
	{
        //static const FName LoadingScreenName(TEXT("/Game/UI/MainMenu/StrategyGame_LoadingScreen.StrategyGame_LoadingScreen"));

        UTexture2D* tmpT2d = LoadObject<UTexture2D>(nullptr, TEXT("/Script/Engine.Texture2D'/Game/UI/MainMenu/StrategyGame_LoadingScreen.StrategyGame_LoadingScreen'"));

       // LoadingScreenBrush = MakeShareable( new FStrategyGameLoadingScreenBrush( LoadingScreenName, FVector2f(1920.f,1080.f) ) );
        LoadingScreenBrush = FDeferredCleanupSlateBrush::CreateBrush(reinterpret_cast<UTexture*>(tmpT2d) , FVector2f(1920.f,1080.f)  )  ;

		ChildSlot
		[
			SNew(SOverlay)
			+SOverlay::Slot()
			.HAlign(HAlign_Fill)
			.VAlign(VAlign_Fill)
			[
				SNew(SImage)
                .Image(LoadingScreenBrush.IsValid() ? LoadingScreenBrush->GetSlateBrush() : nullptr)
			]
			+SOverlay::Slot()
			.HAlign(HAlign_Fill)
			.VAlign(VAlign_Fill)
			[
				SNew(SVerticalBox)
				+SVerticalBox::Slot()
				.VAlign(VAlign_Bottom)
				.HAlign(HAlign_Right)
				.Padding(FMargin(10.0f))
				[
					SNew(SThrobber)
					.Visibility(this, &SStrategyLoadingScreen::GetLoadIndicatorVisibility)
				]
			]
		];
	}

private:
	EVisibility GetLoadIndicatorVisibility() const
	{
		bool Vis =  GetMoviePlayer()->IsLoadingFinished();
		return GetMoviePlayer()->IsLoadingFinished() ? EVisibility::Collapsed : EVisibility::Visible;
	}
	
	/** loading screen image brush */
//	TSharedPtr<FSlateDynamicImageBrush> LoadingScreenBrush;
    TSharedPtr<FDeferredCleanupSlateBrush> LoadingScreenBrush;
};

class FStrategyGameLoadingScreenModule : public IStrategyGameLoadingScreenModule
{
public:
	virtual void StartupModule() override
	{
		//force load for cooker reference
		LoadObject<UObject>(NULL, TEXT("/Game/UI/MainMenu/StrategyGame_LoadingScreen.StrategyGame_LoadingScreen") );

		if (IsMoviePlayerEnabled())
		{
			CreateScreen();
		}
	}
	
	virtual bool IsGameModule() const override
	{
		return true;
	}

	virtual void StartInGameLoadingScreen() override
	{
		CreateScreen();
	}

	virtual void CreateScreen()
	{
		FLoadingScreenAttributes LoadingScreen;
		LoadingScreen.bAutoCompleteWhenLoadingCompletes = true;
		LoadingScreen.MinimumLoadingScreenDisplayTime = 0.f;
		LoadingScreen.WidgetLoadingScreen = SNew(SStrategyLoadingScreen);
		GetMoviePlayer()->SetupLoadingScreen(LoadingScreen);
	}

};

IMPLEMENT_GAME_MODULE(FStrategyGameLoadingScreenModule, StrategyGameLoadingScreen);
