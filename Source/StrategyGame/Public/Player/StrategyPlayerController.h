// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.

#pragma once


#include "GameFramework/PlayerController.h"




#include "Interfaces/StrategyTeamInterface.h"
#include "StrategyPlayerController.generated.h"

class AStrategySpectatorPawn;
class UStrategyCameraComponent;
class UInputAction;
	
UCLASS( )
class AStrategyPlayerController : public APlayerController, public IStrategyTeamInterface
{
	GENERATED_UCLASS_BODY()

public:
	// Begin PlayerController interface
	/** fixed rotation */
	virtual void UpdateRotation(float DeltaTime) override;


	// Begin StrategyTeamInterface interface
	virtual uint8 GetTeamNum() const override;
	// End StrategyTeamInterface interface
	
	/** set desired camera position. */
	void SetCameraTarget(const FVector& CameraTarget);

	/** helper function to toggle input detection. */
	void SetIgnoreInput(bool bIgnore);

	/** Input handlers. */
	void OnTapPressed(const FVector2D& ScreenPosition, float DownTime);
	void OnHoldPressed(const FVector2D& ScreenPosition, float DownTime);
	void OnHoldReleased(const FVector2D& ScreenPosition, float DownTime);
	void OnSwipeStarted(const FVector2D& AnchorPosition, float DownTime);
	void OnSwipeUpdate(const FVector2D& ScreenPosition, float DownTime);
	void OnSwipeReleased(const FVector2D& ScreenPosition, float DownTime);
	void OnSwipeTwoPointsStarted(const FVector2D& ScreenPosition1, const FVector2D& ScreenPosition2, float DownTime);
	void OnSwipeTwoPointsUpdate(const FVector2D& ScreenPosition1, const FVector2D& ScreenPosition2, float DownTime);
	void OnPinchStarted(const FVector2D& AnchorPosition1, const FVector2D& AnchorPosition2, float DownTime);
	void OnPinchUpdate(const FVector2D& ScreenPosition1, const FVector2D& ScreenPosition2, float DownTime);
    // APlayerController interface
  //  virtual bool InputTouch(const FTouchId TouchId, const ETouchType::Type Type, const FVector2D &TouchLocation, const float Force, const uint64 Timestamp) override;

	/** Toggles the ingame menu display. */
	void OnToggleInGameMenu();

	/** Handler for mouse leaving the minimap. */
	void MouseLeftMinimap();

	/** Handler for mouse pressed over minimap. */
	void MousePressedOverMinimap();
	
	/** Handler for mouse release over minimap. */
	void MouseReleasedOverMinimap();

    //
    float calculateDpiUIScale(float timeVal);




    UPROPERTY()
    TObjectPtr<class UInputMappingContext> TootInputMappingCtx;

    UPROPERTY()
      UInputAction* ActLMBClicked ;
    UPROPERTY()
      UInputAction* ActTapped ;
    UPROPERTY()
      UInputAction* ActPanning ;
     UPROPERTY()
       UInputAction* ActPinching ;


     UPROPERTY()
       UInputAction* ActMouseWheel ;



protected:
    /** update input detection */
    virtual void ProcessPlayerInput(const float DeltaTime, const bool bGamePaused) override;
    virtual void SetupInputComponent() override;
    // End PlayerController interface
	/** if set, input and camera updates will be ignored */
	uint8 bIgnoreInput : 1;

	/** currently selected actor */
	TWeakObjectPtr<AActor> SelectedActor;

	/** Swipe anchor. */
	FVector SwipeAnchor3D;

	FVector2D PrevSwipeScreenPosition;

	/** Previous swipe mid point. */
	FVector2D PrevSwipeMidPoint;

	/** Custom input handler. */
	UPROPERTY()
    TObjectPtr< class UStrategyInput > InputHandler;

	/** 
	 * Change current selection (on toggle on the same). 
	 *
	 * @param	NewFocus	Actor to focus on.
	 * @param	NewPosition	
	 */
	void SetSelectedActor(AActor* NewFocus, const FVector& NewPosition);

	/** 
	 * Get friendly target under screen space coordinates.
	 *
	 * @param	ScreenPoint	Screen coordinates to check
	 * @param	WorldPoint	Point in the world the screen coordinates projected onto.
	 */
	AActor* GetFriendlyTarget(const FVector2D& ScreenPoint, FVector& WorldPoint) const;

	/** 
	 * Get audio listener position and orientation.
	 * 
	 * @param	
	 * @param	
	 * @param	
     */
    // tootzoe
      virtual void GetAudioListenerPosition(FVector& Location, FVector& FrontDir, FVector& RightDir) const override;
     // virtual void GetAudioListenerPosition(FVector& OutLocation, FVector& OutFrontDir, FVector& OutRightDir) const;


private:
  //  void ActLMBClicked_Handler(const struct FInputActionValue& ActionValue);
    void ActTapped_Handler(const struct FInputActionValue& ActionValue);
    void ActPanStart_Handler(const struct FInputActionValue& ActionValue);
    void ActPanning_Handler(const struct FInputActionValue& ActionValue);
    void ActPanEnd_Handler(const struct FInputActionValue& ActionValue);


private:
	/** Helper to return cast version of Spectator pawn. */		
	AStrategySpectatorPawn* GetStrategySpectatorPawn() const;
	
	/** Helper to return camera component via spectator pawn. */
	UStrategyCameraComponent* GetCameraComponent() const;

 };
