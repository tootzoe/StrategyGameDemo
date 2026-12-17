

# TOOTzoe @ 2026-12-04

#TEMPLATE = app
CONFIG += console
CONFIG -= app_bundle
CONFIG -= qt


## Module 1
DEFINES += "STRATEGYGAME_API=__declspec(dllexport)"
win32 {
INCLUDEPATH += ../Intermediate/Build/Win64/UnrealEditor/Inc/StrategyGame/UHT
}
macx {
INCLUDEPATH += ../Intermediate/Build/Mac/UnrealEditor/Inc/StrategyGame/UHT
}
INCLUDEPATH += StrategyGame
INCLUDEPATH += StrategyGame/Private
INCLUDEPATH += StrategyGame/Private/AI
INCLUDEPATH += StrategyGame/Private/Buildings
INCLUDEPATH += StrategyGame/Private/Pawns
INCLUDEPATH += StrategyGame/Private/Player
INCLUDEPATH += StrategyGame/Private/UI
INCLUDEPATH += StrategyGame/Private/UI/Menu
INCLUDEPATH += StrategyGame/Private/UI/Style
INCLUDEPATH += StrategyGame/Private/UI/Widgets
INCLUDEPATH += StrategyGame/Public
INCLUDEPATH += StrategyGame/Public/AI
INCLUDEPATH += StrategyGame/Public/Buildings
INCLUDEPATH += StrategyGame/Public/Interfaces
INCLUDEPATH += StrategyGame/Public/Menu
INCLUDEPATH += StrategyGame/Public/Pawns
INCLUDEPATH += StrategyGame/Public/Player
INCLUDEPATH += StrategyGame/Public/UI
INCLUDEPATH += StrategyGame/Resources
INCLUDEPATH += StrategyGame/Resources/Windows
## Module 1 end 


## Module 2
DEFINES += "STRATEGYGAMELOADINGSCREEN_API=__declspec(dllexport)"
win32 {
INCLUDEPATH += ../Intermediate/Build/Win64/UnrealEditor/Inc/StrategyGameLoadingScreen/UHT
}
macx {
INCLUDEPATH += ../Intermediate/Build/Mac/UnrealEditor/Inc/StrategyGameLoadingScreen/UHT
}
INCLUDEPATH += StrategyGameLoadingScreen
INCLUDEPATH += StrategyGameLoadingScreen/Private
INCLUDEPATH += StrategyGameLoadingScreen/Public
## Module 2 end 




#
# this is true during development with unreal-editor...

DEFINES += "WITH_EDITORONLY_DATA=1"

## this project only
DEFINES += PLATFORM_ANDROID PLATFORM_IOS PLATFORM_DESKTOP
##

# we should follow UE project struct to include files, start from prj.Build.cs folder
#
#  The Thirdparty libs
#
include(defs.pri)
include(inc.pri)
#
## this project only
## INCLUDEPATH += $$UESRCROOT/Runtime/Renderer/Private
PLUGINSROOT = ../Plugins







HEADERS += \
StrategyGame/Private/UI/Menu/SStrategyMenuItem.h \
StrategyGame/Private/UI/Menu/SStrategyMenuWidget.h \
StrategyGame/Private/UI/Menu/StrategyMenuItem.h \
StrategyGame/Private/UI/Style/StrategyHUDSoundsWidgetStyle.h \
StrategyGame/Private/UI/Style/StrategyHUDWidgetStyle.h \
StrategyGame/Private/UI/Style/StrategyMenuWidgetStyle.h \
StrategyGame/Private/UI/Style/StrategyStyle.h \
StrategyGame/Private/UI/Widgets/SStrategyActionGrid.h \
StrategyGame/Private/UI/Widgets/SStrategyButtonWidget.h \
StrategyGame/Private/UI/Widgets/SStrategyMiniMapWidget.h \
StrategyGame/Private/UI/Widgets/SStrategySlateHUDWidget.h \
StrategyGame/Private/UI/Widgets/SStrategyTitle.h \
StrategyGame/Public/StrategyGame.h \
StrategyGame/Public/StrategyGameBlueprintLibrary.h \
StrategyGame/Public/StrategyGameMode.h \
StrategyGame/Public/StrategyGameState.h \
StrategyGame/Public/StrategyHelpers.h \
StrategyGame/Public/StrategyMiniMapCapture.h \
StrategyGame/Public/StrategyProjectile.h \
StrategyGame/Public/StrategyResourceNode.h \
StrategyGame/Public/StrategyTypes.h \
StrategyGame/Public/AI/StrategyAIAction.h \
StrategyGame/Public/AI/StrategyAIAction_AttackTarget.h \
StrategyGame/Public/AI/StrategyAIAction_MoveToBrewery.h \
StrategyGame/Public/AI/StrategyAIController.h \
StrategyGame/Public/AI/StrategyAIDirector.h \
StrategyGame/Public/AI/StrategyAIPerceptionComponent.h \
StrategyGame/Public/AI/StrategyAISensingComponent.h \
StrategyGame/Public/Buildings/StrategyBuilding.h \
StrategyGame/Public/Buildings/StrategyBuilding_Brewery.h \
StrategyGame/Public/Interfaces/StrategyInputInterface.h \
StrategyGame/Public/Interfaces/StrategySelectionInterface.h \
StrategyGame/Public/Interfaces/StrategyTeamInterface.h \
StrategyGame/Public/Menu/StrategyMenuGameMode.h \
StrategyGame/Public/Menu/StrategyMenuHUD.h \
StrategyGame/Public/Menu/StrategyMenuPlayerController.h \
StrategyGame/Public/Pawns/StrategyAnimInstance.h \
StrategyGame/Public/Pawns/StrategyAttachment.h \
StrategyGame/Public/Pawns/StrategyCameraComponent.h \
StrategyGame/Public/Pawns/StrategyChar.h \
StrategyGame/Public/Pawns/StrategySpectatorPawn.h \
StrategyGame/Public/Pawns/StrategySpectatorPawnMovement.h \
StrategyGame/Public/Player/StrategyCheatManager.h \
StrategyGame/Public/Player/StrategyInput.h \
StrategyGame/Public/Player/StrategyPlayerController.h \
StrategyGame/Public/UI/StrategyHUD.h \
StrategyGameLoadingScreen/Public/StrategyGameLoadingScreen.h

SOURCES += \
StrategyGame/Private/StrategyGameBlueprintLibrary.cpp \
StrategyGame/Private/StrategyGameMode.cpp \
StrategyGame/Private/StrategyGameModule.cpp \
StrategyGame/Private/StrategyGameState.cpp \
StrategyGame/Private/StrategyHelpers.cpp \
StrategyGame/Private/StrategyInterfaces.cpp \
StrategyGame/Private/StrategyMiniMapCapture.cpp \
StrategyGame/Private/StrategyProjectile.cpp \
StrategyGame/Private/StrategyResourceNode.cpp \
StrategyGame/Private/AI/StrategyAIAction.cpp \
StrategyGame/Private/AI/StrategyAIAction_AttackTarget.cpp \
StrategyGame/Private/AI/StrategyAIAction_MoveToBrewery.cpp \
StrategyGame/Private/AI/StrategyAIController.cpp \
StrategyGame/Private/AI/StrategyAIDirector.cpp \
StrategyGame/Private/AI/StrategyAIPerceptionComponent.cpp \
StrategyGame/Private/AI/StrategyAISensingComponent.cpp \
StrategyGame/Private/Buildings/StrategyBuilding.cpp \
StrategyGame/Private/Buildings/StrategyBuilding_Brewery.cpp \
StrategyGame/Private/Pawns/StrategyAnimInstance.cpp \
StrategyGame/Private/Pawns/StrategyAttachment.cpp \
StrategyGame/Private/Pawns/StrategyCameraComponent.cpp \
StrategyGame/Private/Pawns/StrategyChar.cpp \
StrategyGame/Private/Pawns/StrategySpectatorPawn.cpp \
StrategyGame/Private/Pawns/StrategySpectatorPawnMovement.cpp \
StrategyGame/Private/Player/StrategyCheatManager.cpp \
StrategyGame/Private/Player/StrategyInput.cpp \
StrategyGame/Private/Player/StrategyPlayerController.cpp \
StrategyGame/Private/UI/StrategyHUD.cpp \
StrategyGame/Private/UI/Menu/SStrategyMenuItem.cpp \
StrategyGame/Private/UI/Menu/SStrategyMenuWidget.cpp \
StrategyGame/Private/UI/Menu/StrategyMenuGameMode.cpp \
StrategyGame/Private/UI/Menu/StrategyMenuHUD.cpp \
StrategyGame/Private/UI/Menu/StrategyMenuPlayerController.cpp \
StrategyGame/Private/UI/Style/StrategyHUDSoundsWidgetStyle.cpp \
StrategyGame/Private/UI/Style/StrategyHUDWidgetStyle.cpp \
StrategyGame/Private/UI/Style/StrategyMenuWidgetStyle.cpp \
StrategyGame/Private/UI/Style/StrategyStyle.cpp \
StrategyGame/Private/UI/Widgets/SStrategyActionGrid.cpp \
StrategyGame/Private/UI/Widgets/SStrategyButtonWidget.cpp \
StrategyGame/Private/UI/Widgets/SStrategyMiniMapWidget.cpp \
StrategyGame/Private/UI/Widgets/SStrategySlateHUDWidget.cpp \
StrategyGame/Private/UI/Widgets/SStrategyTitle.cpp \
StrategyGameLoadingScreen/Private/StrategyGameLoadingScreen.cpp

DISTFILES += \
../AngkorLegends.uproject \
StrategyGame.Target.cs \
StrategyGameEditor.Target.cs \
StrategyGame/StrategyGame.Build.cs \
StrategyGameLoadingScreen/StrategyGameLoadingScreen.Build.cs \
../Config/DefaultDeviceProfiles.ini \
../Config/DefaultEditor.ini \
../Config/DefaultEngine.ini \
../Config/DefaultGame.ini \
../Config/DefaultInput.ini \
../Config/Android/AndroidEngine.ini \
../Content/Python/MultipleLightsIntensity.py

