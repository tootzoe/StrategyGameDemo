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


#include "AI/StrategyAIPerceptionComponent.h"

#include "Perception/AISenseConfig_Sight.h"

#include "Pawns/StrategyChar.h"
#include "StrategyGameMode.h"
#include "Perception/AIPerceptionTypes.h"

#include UE_INLINE_GENERATED_CPP_BY_NAME(StrategyAIPerceptionComponent)


UStrategyAIPerceptionComponent::UStrategyAIPerceptionComponent(const FObjectInitializer& ObjectInitializer)
: Super(ObjectInitializer)
{

    AISightConf = CreateDefaultSubobject<UAISenseConfig_Sight>(TEXT("SenseConf_Sight"));
    if(IsValid(AISightConf)){


        AISightConf->SightRadius = 2200.f;
        AISightConf->LoseSightRadius = 2400.f;
        AISightConf->PeripheralVisionAngleDegrees = 180.f;

        AISightConf->SetMaxAge(5.f);

        AISightConf->DetectionByAffiliation .bDetectEnemies = true ;
        AISightConf->DetectionByAffiliation.bDetectNeutrals = true;
        AISightConf->DetectionByAffiliation.bDetectFriendlies = false;


        ConfigureSense(*AISightConf);
        SetDominantSense(AISightConf->GetSenseImplementation());

         OnTargetPerceptionUpdated.  AddDynamic(this, &UStrategyAIPerceptionComponent::ActorPerceptionUpdatedHandler );

    }


}


void UStrategyAIPerceptionComponent::InitializeComponent()
{
    Super::InitializeComponent();


}

void UStrategyAIPerceptionComponent::ActorPerceptionUpdatedHandler(AActor *Actor, FAIStimulus Stimulus)
{
    const AActor* const Owner = GetOwner();
    if(!IsValid(Owner) || (Owner->GetWorld() == nullptr)){
            return;
    }

    AStrategyChar* tmpCharacter = Cast<AStrategyChar>(Actor);

    if( Stimulus.WasSuccessfullySensed() && tmpCharacter != nullptr && ShouldCheckVisibilityOf(tmpCharacter) ){

         KnownTargets.AddUnique(tmpCharacter);
    }

        for (int32 i = KnownTargets.Num() - 1; i >= 0; i--)
    {
        const AStrategyChar* TestChar = Cast<AStrategyChar>(KnownTargets[i].Get());
        if (TestChar == nullptr)
        {
            KnownTargets.RemoveAt(i);
        }
    }

}

bool UStrategyAIPerceptionComponent::ShouldCheckVisibilityOf(APawn *Pawn) const
{
    AStrategyChar* const TestChar = Cast<AStrategyChar>(Pawn);
    return   TestChar != nullptr && !TestChar->IsHidden() && TestChar->GetHealth() > 0 && AStrategyGameMode::OnEnemyTeam(Pawn, GetOwner());
}


