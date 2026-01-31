// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SpartaCharacter.generated.h"

class UWidgetComponent;
class USpringArmComponent;
class UCameraComponent;
struct FInputActionValue;

UCLASS()
class NBCPROJ2_API ASpartaCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	ASpartaCharacter();

	UFUNCTION(BlueprintPure,Category="Health")
	float GetHealth() const;

	UFUNCTION(BlueprintCallable,Category="Health")
	void AddHealth(float Amount);

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetMaxHealth() const;


protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float Health;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComp;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	UWidgetComponent* OverHeadWidget;


	UPROPERTY(EditAnywhere,BlueprintReadWrite,Category="Movement")
	float NormalSpeed;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeedMultiplier;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	float SprintSpeed;

	float SlowSpeedMultiplier;
	float SlowSpeed;

	float fIsReverseDelimeter;

	virtual float TakeDamage(
		float DamageAmount,
		struct FDamageEvent const& DamageEvent,
		AController* EventInstigator,
		AActor* DamageCauser
	) override;


	UFUNCTION()
	void Move(const FInputActionValue& Value);
	UFUNCTION()
	void StartJump(const FInputActionValue& Value);
	UFUNCTION()
	void StopJump(const FInputActionValue& Value);
	UFUNCTION()
	void Look(const FInputActionValue& Value);
	UFUNCTION()
	void StartSprint(const FInputActionValue& Value);
	UFUNCTION()
	void StopSprint(const FInputActionValue& Value);

	UFUNCTION()
	void StartALT(const FInputActionValue& Value);

	UFUNCTION()
	void StopALT(const FInputActionValue& Value);


	UFUNCTION()
	void Resume(const FInputActionValue& Value);

	void OnDeath();
	void UpdateOverHeadHP();

	TSet<FString> AllDebuff;

	FTimerHandle BlindTimerHandle;
	FTimerHandle SlowTimerHandle;
	FTimerHandle ReverseControllTimerHandle;


public:	

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	void BlindDebuff();
	void SlowedDebuff();
	void ReverseControllDebuff();

	void EraseBlind();
	void EraseSlow();
	void EraseReverseControll();

	TSet<FString> GetAllDebuff();

	FTimerHandle GetBlindTimerHandle();
	FTimerHandle GetSlowTimerHandle();
	FTimerHandle GetReverseControllTimerHandle();

};
