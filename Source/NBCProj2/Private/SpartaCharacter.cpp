// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaCharacter.h"
#include "EnhancedInputComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "SpartaPlayerController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/WidgetComponent.h"
#include "SpartaGameState.h"
#include "Components/TextBlock.h"
#include "Components/Image.h"
#include "Kismet/GameplayStatics.h"

// Sets default values
ASpartaCharacter::ASpartaCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f;
	SpringArmComp->bUsePawnControlRotation = true;

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp,USpringArmComponent::SocketName);
	CameraComp->bUsePawnControlRotation = false;

	NormalSpeed = 600.0f;
	SprintSpeedMultiplier = 2.5f;
	SlowSpeedMultiplier = 0.8f;
	SprintSpeed = NormalSpeed * SprintSpeedMultiplier;
	SlowSpeed = NormalSpeed * SlowSpeedMultiplier;

	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;

	MaxHealth = 100.0f;
	Health = MaxHealth;
	OverHeadWidget = nullptr;
	/*
	OverHeadWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("OverHeadWidget"));
	OverHeadWidget->SetupAttachment(GetMesh());
	OverHeadWidget->SetWidgetSpace(EWidgetSpace::Screen);
	*/
	fIsReverseDelimeter = 1.0f;
}

// Called when the game starts or when spawned
void ASpartaCharacter::BeginPlay()
{
	Super::BeginPlay();
	UpdateOverHeadHP();
}


// Called to bind functionality to input
void ASpartaCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (ASpartaPlayerController* PlayerController = Cast<ASpartaPlayerController>(GetController()))
		{
			if (PlayerController->MoveAction)
			{
				EnhancedInput->BindAction(
					PlayerController->MoveAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaCharacter::Move
				);
			}
			if (PlayerController->JumpAction)
			{
				EnhancedInput->BindAction(
					PlayerController->JumpAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaCharacter::StartJump
				);

				EnhancedInput->BindAction(
					PlayerController->JumpAction,
					ETriggerEvent::Completed,
					this,
					&ASpartaCharacter::StopJump
				);
			}

			if (PlayerController->LookAction)
			{
				EnhancedInput->BindAction(
					PlayerController->LookAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaCharacter::Look
				);
			}
			if (PlayerController->SprintAction)
			{
				EnhancedInput->BindAction(
					PlayerController->SprintAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaCharacter::StartSprint
				);

				EnhancedInput->BindAction(
					PlayerController->SprintAction,
					ETriggerEvent::Completed,
					this,
					&ASpartaCharacter::StopSprint
				);
			}
			if (PlayerController->ALTAction)
			{
				EnhancedInput->BindAction(
					PlayerController->ALTAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaCharacter::StartALT
				);

				EnhancedInput->BindAction(
					PlayerController->ALTAction,
					ETriggerEvent::Completed,
					this,
					&ASpartaCharacter::StopALT
				);
			}
			if (PlayerController->ResumeAction)
			{
				EnhancedInput->BindAction(
					PlayerController->ResumeAction,
					ETriggerEvent::Triggered,
					this,
					&ASpartaCharacter::Resume
				);
			}


		}
	}
}

void ASpartaCharacter::BlindDebuff()
{
	AllDebuff.Add(TEXT("Blind"));
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
		{
			if (UUserWidget* HUDWidget = SpartaPlayerController->GetHUDWidget())
			{
				if (UImage* BlindImage = Cast<UImage>(HUDWidget->GetWidgetFromName(TEXT("BlindImage"))))
				{
					BlindImage->SetVisibility(ESlateVisibility::Visible);
				}
			}
		}
	}

	GetWorldTimerManager().SetTimer(
		BlindTimerHandle,
		this,
		&ASpartaCharacter::EraseBlind,
		10.0f,
		false
	);
}



void ASpartaCharacter::SlowedDebuff()
{
	AllDebuff.Add(TEXT("Slow"));

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = SlowSpeed;
	}
	GetWorldTimerManager().SetTimer(
		SlowTimerHandle,
		this,
		&ASpartaCharacter::EraseSlow,
		15.0f,
		false
	);
}

void ASpartaCharacter::ReverseControllDebuff()
{
	AllDebuff.Add(TEXT("Reverse"));
	fIsReverseDelimeter = -1.0f;
	GetWorldTimerManager().SetTimer(
		ReverseControllTimerHandle,
		this,
		&ASpartaCharacter::EraseReverseControll,
		10.0f,
		false
	);
}

void ASpartaCharacter::EraseBlind()
{
	AllDebuff.Remove("Blind");
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
		{
			if (UUserWidget* HUDWidget = SpartaPlayerController->GetHUDWidget())
			{
				if (UImage* BlindImage = Cast<UImage>(HUDWidget->GetWidgetFromName(TEXT("BlindImage"))))
				{
					BlindImage->SetVisibility(ESlateVisibility::Hidden);
				}
			}
		}
	}
}

void ASpartaCharacter::EraseSlow()
{
	AllDebuff.Remove(TEXT("Slow"));

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	}

}

void ASpartaCharacter::EraseReverseControll()
{
	AllDebuff.Remove(TEXT("Reverse"));
	fIsReverseDelimeter = 1.0f;
}

TSet<FString> ASpartaCharacter::GetAllDebuff()
{
	return AllDebuff;
}

FTimerHandle ASpartaCharacter::GetBlindTimerHandle()
{
	return BlindTimerHandle;
}

FTimerHandle ASpartaCharacter::GetSlowTimerHandle()
{
	return SlowTimerHandle;
}

FTimerHandle ASpartaCharacter::GetReverseControllTimerHandle()
{
	return ReverseControllTimerHandle;
}

void ASpartaCharacter::Move(const FInputActionValue& Value)
{
	if (!Controller) return;


	const FVector2D MoveInput = Value.Get<FVector2D > ();
	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		AddMovementInput(GetActorForwardVector(),MoveInput.X*fIsReverseDelimeter);
	}

	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		AddMovementInput(GetActorRightVector(), MoveInput.Y*fIsReverseDelimeter);
	}
}
void ASpartaCharacter::StartJump(const FInputActionValue& Value)
{
	if (Value.Get<bool>())
	{
		Jump();
	}
}

void ASpartaCharacter::StopJump(const FInputActionValue& Value)
{
	if (!Value.Get<bool>())
	{
		StopJumping();
	}
}

void ASpartaCharacter::Look(const FInputActionValue& Value)
{
	FVector2D LookInput = Value.Get<FVector2D>();

	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);
}

void ASpartaCharacter::StartSprint(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		if (GetCharacterMovement()->MaxWalkSpeed < NormalSpeed) return;
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void ASpartaCharacter::StopSprint(const FInputActionValue& Value)
{
	if (GetCharacterMovement())
	{
		if (GetCharacterMovement()->MaxWalkSpeed < NormalSpeed) return;
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	}
}

void ASpartaCharacter::StartALT(const FInputActionValue& Value)
{
	if (ASpartaPlayerController* PlayerController = Cast<ASpartaPlayerController>(GetController()))
	if (PlayerController)
	{
		PlayerController->bShowMouseCursor = true;
		PlayerController->SetInputMode(FInputModeGameAndUI());
	}
}

void ASpartaCharacter::StopALT(const FInputActionValue& Value)
{
	if (ASpartaPlayerController* PlayerController = Cast<ASpartaPlayerController>(GetController()))
		if (PlayerController)
		{
			PlayerController->bShowMouseCursor = false;
			PlayerController->SetInputMode(FInputModeGameOnly());
		}

}





float ASpartaCharacter::GetHealth() const
{
	return Health;
}

float ASpartaCharacter::TakeDamage(
	float DamageAmount,
	struct FDamageEvent const& DamageEvent,
	AController* EventInstigator,
	AActor* DamageCauser
)
{
	float ActualDamage=Super::TakeDamage(DamageAmount,DamageEvent,EventInstigator,DamageCauser);

	Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);
	UpdateOverHeadHP();
	if (Health <= 0.0f)
	{
		OnDeath();
	}

	return ActualDamage;

}

void ASpartaCharacter::Resume(const FInputActionValue& Value)
{
	if (UGameplayStatics::IsGamePaused(GetWorld()))
	{
		UGameplayStatics::SetGamePaused(GetWorld(),false);
	}
	
}

void ASpartaCharacter::OnDeath()
{
	ASpartaGameState* SpartaGameState = GetWorld()?GetWorld()->GetGameState<ASpartaGameState>():nullptr;
	if (SpartaGameState)
	{
		SpartaGameState->OnGameOver();
	}
}

void ASpartaCharacter::UpdateOverHeadHP()
{
	if (OverHeadWidget)
	{
		UUserWidget* OverHeadWidgetInstance = OverHeadWidget->GetUserWidgetObject();
		if (OverHeadWidgetInstance)
		{
			if (UTextBlock* HPText = Cast<UTextBlock>(OverHeadWidgetInstance->GetWidgetFromName("OverHeadHP")))
			{
				HPText->SetText(FText::FromString(FString::Printf(TEXT("%.0f/%.0f"), Health, MaxHealth)));
			}
		}
	}
}

void ASpartaCharacter::AddHealth(float Amount)
{
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
	UpdateOverHeadHP();
}

float ASpartaCharacter::GetMaxHealth() const
{
	return MaxHealth;
}

