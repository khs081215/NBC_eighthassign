// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "SlowingItem.generated.h"

/**
 * 
 */
UCLASS()
class NBCPROJ2_API ASlowingItem : public ABaseItem
{
	GENERATED_BODY()
	UFUNCTION()
	virtual void ActivateItem(AActor* Activator) override;
};
