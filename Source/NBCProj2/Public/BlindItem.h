// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "BlindItem.generated.h"

/**
 * 
 */
UCLASS()
class NBCPROJ2_API ABlindItem : public ABaseItem
{
	GENERATED_BODY()
public:
	ABlindItem();

protected:


	UFUNCTION()
	virtual void ActivateItem(AActor* Activator) override;
};
