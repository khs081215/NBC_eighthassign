// Fill out your copyright notice in the Description page of Project Settings.


#include "BlindItem.h"
#include "SpartaCharacter.h"

ABlindItem::ABlindItem()
{
}

void ABlindItem::ActivateItem(AActor* Activator)
{
    if (Activator && Activator->ActorHasTag("Player"))
    {
        if (ASpartaCharacter* PlayerCharacter = Cast<ASpartaCharacter>(Activator))
        {
            PlayerCharacter->BlindDebuff();
            Super::ActivateItem(Activator);
        }
        DestroyItem();
    }
}
