// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "ReverseControllItem.generated.h"

/**
 * 
 */
UCLASS()
class NBCPROJ2_API AReverseControllItem : public ABaseItem
{
	GENERATED_BODY()
protected:


	UFUNCTION()
	virtual void ActivateItem(AActor* Activator) override;
	
};
