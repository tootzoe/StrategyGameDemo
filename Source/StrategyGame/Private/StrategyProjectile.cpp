// Copyright 1998-2015 Epic Games, Inc. All Rights Reserved.

#include "StrategyProjectile.h"

#include "GameFramework/ProjectileMovementComponent.h"
#include "Engine/HitResult.h"

//#include "StrategyGame.h"
#include "StrategyProjectile.h"

AStrategyProjectile::AStrategyProjectile(const FObjectInitializer& ObjectInitializer) 
	: Super(ObjectInitializer)
	, Building(NULL)
	, ConstantDamage(false)
{
	bInitialized = false;

	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.TickGroup = TG_PrePhysics;
	PrimaryActorTick.bStartWithTickEnabled = false;

	CollisionComp = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComp"));
	CollisionComp->InitSphereRadius(1.0f);
	CollisionComp->AlwaysLoadOnClient = true;
	CollisionComp->AlwaysLoadOnServer = true;
	CollisionComp->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollisionComp->SetCollisionObjectType(COLLISION_PROJECTILE);
	CollisionComp->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollisionComp->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	CollisionComp->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
    //CollisionComp->bCanEverAffectNavigation = false;  // tootzoe

	RootComponent = CollisionComp;

	MovementComp = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileComp"));
    // MovementComp->UpdatedComponent = CollisionComp;
    MovementComp->SetUpdatedComponent(CollisionComp);     ;
	MovementComp->ProjectileGravityScale = 0.0f;

	DamageType = UDamageType::StaticClass();
}

void AStrategyProjectile::InitProjectile(const FVector& Direction, uint8 InTeamNum, int32 ImpactDamage, float InLifeSpan)
{
	MovementComp->OnProjectileStop.AddDynamic(this, &AStrategyProjectile::OnHit);
	MovementComp->Velocity = MovementComp->InitialSpeed * Direction;
	
	MyTeamNum = InTeamNum;
	RemainingDamage = ImpactDamage;
	SetLifeSpan( InLifeSpan );

	bInitialized = true;
}

void AStrategyProjectile::NotifyActorBeginOverlap(class AActor* OtherActor)
{
	Super::NotifyActorBeginOverlap(OtherActor);

	if (!bInitialized)
	{
		return;
	}

	if (HitActors.Find(OtherActor) != INDEX_NONE)
	{
		return;
	}
	HitActors.AddUnique(OtherActor);

	const AStrategyChar* HitChar = Cast<AStrategyChar>(OtherActor);
	if (HitChar && HitChar->GetTeamNum() > EStrategyTeam::Unknown && HitChar->GetTeamNum() != GetTeamNum())
	{
        FHitResult PawnHit ;

       // PawnHit.HitObjectHandle.   .SetCachedActor(    HitChar);  //tootzoe
		PawnHit.Component = HitChar->GetCapsuleComponent();
		PawnHit.bBlockingHit = true;
		PawnHit.Location = PawnHit.ImpactPoint = GetActorLocation();
		PawnHit.Normal = PawnHit.ImpactNormal = -MovementComp->Velocity.GetSafeNormal();

		OnHit(PawnHit);
	}
}

void AStrategyProjectile::OnHit(FHitResult const& HitResult)
{
	DealDamage(HitResult);
    OnProjectileHit(HitResult.GetActor(), HitResult.ImpactPoint, HitResult.ImpactNormal);

	if (RemainingDamage <= 0)
	{
		OnProjectileDestroyed();
		Destroy();
	}
}

void AStrategyProjectile::DealDamage(FHitResult const& HitResult)
{
    const AStrategyChar* HitChar = Cast<AStrategyChar>(HitResult.GetActor());
	const float PrevHealth = HitChar ? HitChar->Health : 0.0f;

    UGameplayStatics::ApplyPointDamage(HitResult.GetActor(), RemainingDamage, -HitResult.ImpactNormal, HitResult, NULL, this, UDamageType::StaticClass());

	if (HitChar && !ConstantDamage)
	{
		RemainingDamage -= FMath::TruncToInt(PrevHealth - HitChar->Health);
	}
}

void AStrategyProjectile::LifeSpanExpired()
{
	OnProjectileDestroyed();

	Super::LifeSpanExpired();
}

uint8 AStrategyProjectile::GetTeamNum() const
{
	return MyTeamNum;
}


#include "Components/ActorComponent.h"
void AStrategyProjectile::PostLoad()
{
	Super::PostLoad();
	// only do this for BP
	if(IsTemplate() && RootComponent)
    {
        RootComponent->SetRelativeRotation  (FRotator::ZeroRotator) ;
        RootComponent->SetRelativeLocation  ( FVector::ZeroVector);


	}
}
