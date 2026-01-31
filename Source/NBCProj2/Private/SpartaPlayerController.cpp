// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Blueprint/UserWidget.h"
#include "SpartaGameState.h"
#include "SpartaGameInstance.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"


ASpartaPlayerController::ASpartaPlayerController()
    : InputMappingContext(nullptr),
    MoveAction(nullptr),
    JumpAction(nullptr),
    LookAction(nullptr),
    SprintAction(nullptr),
    ALTAction(nullptr),
    ResumeAction(nullptr),
    HUDWidgetClass(nullptr),
    HUDWidgetInstance(nullptr),
    MainmenuWidgetClass(nullptr),
    MainmenuWidgetInstance(nullptr),
    GameOverWidgetClass(nullptr),
    GameOverWidgetInstance(nullptr)

{

}

UUserWidget* ASpartaPlayerController::GetHUDWidget() const
{
    return HUDWidgetInstance;
}

void ASpartaPlayerController::ShowGameHUD()
{
    if (HUDWidgetInstance)
    {
        HUDWidgetInstance->RemoveFromParent();
        HUDWidgetInstance = nullptr;
    }
    if (MainmenuWidgetInstance)
    {
        MainmenuWidgetInstance->RemoveFromParent();
        MainmenuWidgetInstance = nullptr;
    }
    if (GameOverWidgetInstance)
    {
        GameOverWidgetInstance->RemoveFromParent();
        GameOverWidgetInstance = nullptr;
    }
    if (HUDWidgetClass)
    {
        HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
        if (HUDWidgetInstance)
        {
            HUDWidgetInstance->AddToViewport();

            bShowMouseCursor = false;
            SetInputMode(FInputModeGameOnly());
        }
        if (ASpartaGameState* SpartaGameState = Cast<ASpartaGameState>(GetWorld()->GetGameState()))
        {
            SpartaGameState->UpdateHUD();
        }


    }
}

void ASpartaPlayerController::ShowMainMenu(bool bIsRestart)
{
    if (HUDWidgetInstance)
    {
        HUDWidgetInstance->RemoveFromParent();
        HUDWidgetInstance = nullptr;
    }
    if (MainmenuWidgetInstance)
    {
        MainmenuWidgetInstance->RemoveFromParent();
        MainmenuWidgetInstance = nullptr;
    }
    if (GameOverWidgetInstance)
    {
        GameOverWidgetInstance->RemoveFromParent();
        GameOverWidgetInstance = nullptr;
    }
    if (bIsRestart)
    {
        if (GameOverWidgetClass)
        {
            GameOverWidgetInstance = CreateWidget<UUserWidget>(this, GameOverWidgetClass);
            if (GameOverWidgetInstance)
            {
                GameOverWidgetInstance->AddToViewport();
                bShowMouseCursor = true;
                SetInputMode(FInputModeUIOnly());

                if (UTextBlock* ScoreText = Cast<UTextBlock>(GameOverWidgetInstance->GetWidgetFromName("ScoreText")))
                {
                    if (UTextBlock* ScoreTextBack = Cast<UTextBlock>(GameOverWidgetInstance->GetWidgetFromName("ScoreTextBack")))
                    {
                        if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
                        {
                            ScoreText->SetText(FText::FromString(
                                FString::Printf(TEXT("Total Score: %d"), SpartaGameInstance->TotalScore)));
                            ScoreTextBack->SetText(FText::FromString(
                                FString::Printf(TEXT("Total Score: %d"), SpartaGameInstance->TotalScore)));
                        }
                    }

                }
            }
            
        }
    }
    else
    {
        if (MainmenuWidgetClass)
        {
            MainmenuWidgetInstance = CreateWidget<UUserWidget>(this, MainmenuWidgetClass);
            if (MainmenuWidgetInstance)
            {
                MainmenuWidgetInstance->AddToViewport();
                bShowMouseCursor = true;
                SetInputMode(FInputModeUIOnly());
            }

        }
    }

}

void ASpartaPlayerController::StartGame()
{
    if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(UGameplayStatics::GetGameInstance(this)))
    {
        SpartaGameInstance->CurrentLevel = 0;
        SpartaGameInstance->TotalScore = 0;
    }
    UGameplayStatics::OpenLevel(GetWorld(), FName("BasicLevel"));
}

void ASpartaPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
    {
        if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
            LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
        {
            if (InputMappingContext)
            {
                Subsystem->AddMappingContext(InputMappingContext, 0);
            }
        }
    }
    FString CurrentMapName = GetWorld()->GetMapName();
    if (CurrentMapName.Contains("MenuLevel"))
    {
        ShowMainMenu(false);
    }
}
