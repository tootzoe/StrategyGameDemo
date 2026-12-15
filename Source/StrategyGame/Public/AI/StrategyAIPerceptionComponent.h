/**************************************************************************
**   Copyright @ 2026 TOOTzoe.com
**   Special keywords: thor 12/13/2026 2026
**   Environment variables:
**
**
**
**   E-mail : toot@tootzeo.com
**   Tel    : 13802205042
**   Website: http://www.tootzoe.com
**
**************************************************************************/



#ifdef Q_CC_MSVC
#pragma execution_character_set("UTF-8")
#endif


//------------------------------------------------------------------------


#pragma once


#include "CoreMinimal.h"
#include "Perception/AIPerceptionComponent.h"


#include "StrategyAIPerceptionComponent.generated.h"


UCLASS(Config=Game)
class UStrategyAIPerceptionComponent : public UAIPerceptionComponent
{
    GENERATED_UCLASS_BODY()

    UPROPERTY()
    TArray<TWeakObjectPtr<AActor> > KnownTargets;


public:



     virtual void InitializeComponent() override;

     TObjectPtr< class UAISenseConfig_Sight > GetAISightConf()const { return AISightConf;}

     protected:
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="TootAI")
    TObjectPtr< class UAISenseConfig_Sight > AISightConf;


    protected:
        UPROPERTY(config)
        float SightDistance;

    private:
        UFUNCTION()
        void ActorPerceptionUpdatedHandler(AActor*  NewActor, FAIStimulus  Stimulus);


        bool  ShouldCheckVisibilityOf(APawn *Pawn) const;

};

