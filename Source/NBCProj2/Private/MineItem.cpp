// Fill out your copyright notice in the Description page of Project Settings.


#include "MineItem.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"
#include "Particles/Emitter.h"

AMineItem::AMineItem()
{
    ExplosionDelay = 5.0f;
    ExplosionDamage = 35.0f;
    ExplosionRadius = 300.0f;
    ItemType = "Mine";
    bHasExploded = false;
    ExplosionCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ExplosionCollision"));
    ExplosionCollision->InitSphereRadius(ExplosionRadius);
    ExplosionCollision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
    ExplosionCollision->SetupAttachment(Scene);
    ExplosionParticle = nullptr;
}

void AMineItem::ExplodeDelayed(float DelayTime)
{
    if (bHasExploded) return;
    GetWorld()->GetTimerManager().SetTimer(
        ExplosionTimerHandle,
        this,
        &AMineItem::Explode,
        DelayTime,
        false
    );
}

void AMineItem::ActivateItem(AActor* Activator)
{
    if (bHasExploded) return;
    Super::ActivateItem(Activator);
    GetWorld()->GetTimerManager().SetTimer(
        ExplosionTimerHandle,
        this,
        &AMineItem::Explode,
        ExplosionDelay,
        false
    );
    bHasExploded = true;
}




void AMineItem::Explode()
{
    UParticleSystemComponent* Particle=nullptr;
    if (ExplosionParticle)
    {
        AEmitter* ParticleActor2 = GetWorld()->SpawnActor<AEmitter>(AEmitter::StaticClass(), GetActorLocation(), GetActorRotation());
        ParticleActor2->SetTemplate(ExplosionParticle);
        ParticleActor2->SetLifeSpan(2.0f);
    }
    if (ExplosionSound)
    {
        UGameplayStatics::PlaySoundAtLocation(
            GetWorld(),
            ExplosionSound,
            GetActorLocation()
        );
    }

    TArray<AActor*> OverlappingActors;
    ExplosionCollision->GetOverlappingActors(OverlappingActors);

    for (AActor* Actor : OverlappingActors)
    {
        if (Actor && Actor->ActorHasTag("Player"))
        {
            UGameplayStatics::ApplyDamage(
                Actor,
                ExplosionDamage,
                nullptr,
                this,
                UDamageType::StaticClass()
            );
        }
        
    }

    DestroyItem();
    /*
    if (Particle)
    {
        FTimerHandle DestroyParticleTimerHandle;
        GetWorld()->GetTimerManager().SetTimer(
            DestroyParticleTimerHandle,
            [Particle]()
            {
                if (IsValid(Particle))
                {
                    Particle->DestroyComponent();
                }
            },
            2.0f,
            false
        );
    }
    */
}