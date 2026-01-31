// Fill out your copyright notice in the Description page of Project Settings.


#include "SpartaGameState.h"
#include "Kismet/GameplayStatics.h"
#include "SpawnVolume.h"
#include "CoinItem.h"
#include "SpartaGameInstance.h"
#include "SpartaPlayerController.h"
#include "SpartaCharacter.h"
#include "Components/TextBlock.h"
#include "Components/ProgressBar.h"
#include "Components/Image.h"
#include "Blueprint/UserWidget.h"
#include "BaseItem.h"
#include "MineItem.h"

ASpartaGameState::ASpartaGameState()
{
    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;
    LevelDuration = 30.0f;
    CurrentLevelIndex = 0;
    MaxLevels = 3;
    score = 0;
    NowWaveIndex = -1;
    RemainSpawnIndex = 0;
    Limitedtime.Push(60.0f);
    Limitedtime.Push(45.0f);
    Limitedtime.Push(30.0f);

    Spawnnum.Push(3);
    Spawnnum.Push(2);
    Spawnnum.Push(1);

    SpawnItemAmount.Push(20);
    SpawnItemAmount.Push(15);
    SpawnItemAmount.Push(10);

    Lerpfloat = 0.0f;
    PastHealth = 100.0f;
    PastFixedHealth = 100.0f;

    NowDebuffNum = 0;

    BlindTexture2D = nullptr;
    SlowTexture2D = nullptr;
    ReverseTexture2D = nullptr;

}

void ASpartaGameState::BeginPlay()
{
    Super::BeginPlay();
    StartLevel();

    GetWorldTimerManager().SetTimer(
        HUDUpdateHandle,
        this,
        &ASpartaGameState::UpdateHUD,
        0.1f,
        true
    );

    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            if (UUserWidget* HUDWidget = SpartaPlayerController->GetHUDWidget())
            {
                for (int32 i = 0; i < 3; i++)
                {
                    FString ImageWidgetName = FString::Printf(TEXT("DebuffImage%d"), i + 1);
                    FString TimeWidgetName = FString::Printf(TEXT("DebuffPB%d"), i + 1);
                    DebuffImage.Push(Cast<UImage>(HUDWidget->GetWidgetFromName(*ImageWidgetName)));
                    DebuffTime.Push(Cast<UProgressBar>(HUDWidget->GetWidgetFromName(*TimeWidgetName)));
                }
            }
        }
    }


}

int32 ASpartaGameState::GetScore() const
{
    return score;
}

void ASpartaGameState::AddScore(int32 Amount)
{
    if (UGameInstance* GameInstance = GetGameInstance())
    {
        if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance))
        {
            SpartaGameInstance->AddToScore(Amount);
        }
    }
    score += Amount;
}

void ASpartaGameState::OnGameOver()
{
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            SpartaPlayerController->ShowMainMenu(true);
        }
    }

}

void ASpartaGameState::StartLevel()
{
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            SpartaPlayerController->ShowGameHUD();
        }
    }

    if (UGameInstance* GameInstance = GetGameInstance())
    {
        if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance))
        {
            CurrentLevelIndex = SpartaGameInstance->CurrentLevel;
        }
    }
    FString LevelName = GetWorld() ? GetWorld()->GetMapName() : "";
    if (!LevelName.Contains("MenuLevel"))
    {
        StartWave();
    }
}

void ASpartaGameState::StartWave()
{
    if (GetWorld() == nullptr || GetWorld()->bIsTearingDown || !IsValid(this))
    {
        return;
    }
    SpawnedCoinCount = 0;
    CollectedCoinCount = 0;
    NowWaveIndex = FMath::Clamp(NowWaveIndex + 1, 0, 2);
    RemainSpawnIndex = Spawnnum[NowWaveIndex];

    if (NowWaveIndex < 2)
    {
        GetWorldTimerManager().ClearTimer(LevelTimerHandle);
        GetWorldTimerManager().SetTimer(
            LevelTimerHandle,
            this,
            &ASpartaGameState::StartWave,
            Limitedtime[NowWaveIndex],
            false
        );

    }
    else
    {
        GetWorldTimerManager().ClearTimer(LevelTimerHandle);
        GetWorldTimerManager().SetTimer(
            LevelTimerHandle,
            this,
            &ASpartaGameState::OnLevelTimeUp,
            Limitedtime[NowWaveIndex],
            false
        );
    }
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Red, FString::Printf(TEXT("Wave %d 시작!"), NowWaveIndex + 1));
    }

    if (!WaveItem.IsEmpty())
    {
        for (AActor* item : WaveItem)
        {
            if (item != nullptr)
            {
                item->SetActorHiddenInGame(true);
                if (ABaseItem* BaseItem = Cast<ABaseItem>(item))
                {
                    BaseItem->DestroyItem();
                }
            }
        }
        WaveItem.Reset();
    }

    StartSpawn();



}

void ASpartaGameState::StartSpawn()
{
    if (GetWorld() == nullptr || GetWorld()->bIsTearingDown || !IsValid(this))
    {
        return;
    }
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Blue, FString::Printf(TEXT("Spwan Started")));
    }





    if (NowWaveIndex == 1)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("RED ZONE APPEAR!"));
        }
        SpawnRandomItemAmount(10, "RedZone");

    }
    else if (NowWaveIndex == 2)
    {
        if (GEngine)
        {
            GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Green, TEXT("RED ZONE APPEAR!"));
        }
        SpawnRandomItemAmount(40, "RedZone");
    }

    SpawnRandomItemAmount(SpawnItemAmount[NowWaveIndex], "SpawnVolume");



    if (RemainSpawnIndex > 0)
    {
        RemainSpawnIndex -= 1;
        GetWorldTimerManager().ClearTimer(WaveTimerHandle);
        GetWorldTimerManager().SetTimer(
            WaveTimerHandle,
            this,
            &ASpartaGameState::StartSpawn,
            Limitedtime[NowWaveIndex] / (float)Spawnnum[NowWaveIndex],
            false
        );
    }
}


void ASpartaGameState::SpawnRandomItemAmount(int32 Amount, FString VolumeName)
{



    TArray<AActor*> FoundVolumes;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundVolumes);
    const int32 ItemToSpawn = Amount;

    for (int32 i = 0; i < ItemToSpawn; i++)
    {
        if (FoundVolumes.Num() > 0)
        {
            for (AActor* FVol : FoundVolumes)
            {
                if (FVol->GetName().Contains(VolumeName))
                {
                    ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(FVol);
                    if (SpawnVolume)
                    {
                        AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
                        if (SpawnedActor)
                        {
                            if (SpawnedActor->GetName().Contains("Strong"))
                            {
                                if (AMineItem* StrongMineItem = Cast<AMineItem>(SpawnedActor))
                                {
                                    StrongMineItem->ExplodeDelayed(2.0f);
                                }
                            }
                            else
                            {
                                WaveItem.Push(SpawnedActor);
                            }


                        }
                        if (SpawnedActor && SpawnedActor->IsA(ACoinItem::StaticClass()))
                        {
                            SpawnedCoinCount++;
                        }

                    }
                    break;
                }
            }

        }
    }

}

void ASpartaGameState::OnLevelTimeUp()
{
    EndLevel();
}

void ASpartaGameState::EndLevel()
{
    GetWorldTimerManager().ClearAllTimersForObject(this);;



    if (UGameInstance* GameInstance = GetGameInstance())
    {

        if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance))
        {
            CurrentLevelIndex++;
            SpartaGameInstance->CurrentLevel = CurrentLevelIndex;
        }
    }


    if (CurrentLevelIndex >= MaxLevels)
    {
        OnGameOver();
        return;
    }
    if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
    {
        UE_LOG(LogTemp, Warning, TEXT("%d"), CurrentLevelIndex);
        UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
    }
}

void ASpartaGameState::OnCoinCollected()
{
    CollectedCoinCount++;
    UE_LOG(LogTemp, Warning, TEXT("%d / %d"), CollectedCoinCount, SpawnedCoinCount);
    if (GEngine)
    {
        GEngine->AddOnScreenDebugMessage(-1, 5.0f, FColor::Black, FString::Printf(TEXT("%d / %d"), CollectedCoinCount, SpawnedCoinCount));
    }
    if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
    {
        if (RemainSpawnIndex > 0)
        {
            StartSpawn();
        }
        else
        {
            if (NowWaveIndex >= 2)
            {
                OnLevelTimeUp();
            }
            else
            {
                StartWave();
            }
        }
    }
}

void ASpartaGameState::UpdateHUD()
{
    if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
    {
        if (ASpartaPlayerController* SpartaPlayerController = Cast<ASpartaPlayerController>(PlayerController))
        {
            if (UUserWidget* HUDWidget = SpartaPlayerController->GetHUDWidget())
            {
                if (UProgressBar* TimeProgressBar = Cast<UProgressBar>(HUDWidget->GetWidgetFromName(TEXT("TimeProgressBar"))))
                {
                    float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
                    TimeProgressBar->SetPercent(FMath::Clamp(RemainingTime / (float)Limitedtime[FMath::Clamp(NowWaveIndex, 0, 2)], 0.f, 1.f));
                }

                if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Score"))))
                {
                    if (UTextBlock* ScoreTextBack = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("ScoreBack"))))
                    {
                        if (UGameInstance* GameInstance = GetWorld()->GetGameInstance())
                        {
                            if (USpartaGameInstance* SpartaGameInstance = Cast<USpartaGameInstance>(GameInstance))
                            {
                                ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), SpartaGameInstance->TotalScore)));
                                ScoreTextBack->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), SpartaGameInstance->TotalScore)));
                            }
                        }
                    }
                }

                if (UTextBlock* Level = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Level"))))
                {
                    if (UTextBlock* LevelBack = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("LevelBack"))))
                    {
                        FString LevelStringBuffer = "Default";
                        if (CurrentLevelIndex == 0)
                        {
                            LevelStringBuffer = TEXT("Easy");
                        }
                        if (CurrentLevelIndex == 1)
                        {
                            LevelStringBuffer = TEXT("Normal");
                        }
                        if (CurrentLevelIndex == 2)
                        {
                            LevelStringBuffer = TEXT("Hard");
                        }
                        Level->SetText(FText::FromString(LevelStringBuffer));
                        LevelBack->SetText(FText::FromString(LevelStringBuffer));
                    }

                }


                if (UProgressBar* TimeProgressBar = Cast<UProgressBar>(HUDWidget->GetWidgetFromName(TEXT("TimeProgressBar"))))
                {
                    float RemainingTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
                    TimeProgressBar->SetPercent(FMath::Clamp(RemainingTime / (float)Limitedtime[FMath::Clamp(NowWaveIndex, 0, 2)], 0.f, 1.f));
                }

                if (UProgressBar* HPProgressBar = Cast<UProgressBar>(HUDWidget->GetWidgetFromName(TEXT("HPProgressBar"))))
                {
                    if (UProgressBar* HPProgressBarDelay = Cast<UProgressBar>(HUDWidget->GetWidgetFromName(TEXT("HPProgressBarDelay"))))
                    {
                        if (ACharacter* Character = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0))
                        {
                            if (ASpartaCharacter* SpartaCharacter = Cast<ASpartaCharacter>(Character))
                            {
                                float HP = SpartaCharacter->GetHealth();
                                float MaxHP = SpartaCharacter->GetMaxHealth();
                                HPProgressBar->SetPercent(FMath::Clamp(HP / (float)MaxHP, 0.f, 1.f));
                                if (PastHealth <= HP)
                                {
                                    PastHealth = HP;
                                }
                                else
                                {
                                    PastFixedHealth = PastHealth;
                                    PastHealth = HP;
                                    Lerpfloat = 0.0f;
                                    UFunction* PlayBleedingAnim = HUDWidget->FindFunction(FName("PlayBleedingAnim"));
                                    if (PlayBleedingAnim)
                                    {
                                        HUDWidget->ProcessEvent(PlayBleedingAnim, nullptr);
                                    }

                                }
                                if (PastFixedHealth < HP)
                                {
                                    PastFixedHealth = HP;
                                }
                                if (Lerpfloat <= 1.0f)
                                {
                                    Lerpfloat += 0.05f;
                                }

                                float DelayHP = FMath::Lerp(PastFixedHealth, HP, FMath::Clamp(Lerpfloat, 0.f, 1.f));
                                HPProgressBarDelay->SetPercent(FMath::Clamp(DelayHP / (float)MaxHP, 0.f, 1.f));
                            }
                        }
                    }
                }
                if (DebuffImage.Num() == 3 && NowDebuffNum < 3)
                {
                    if (BlindTexture2D)
                    {
                        if (DebuffImage[NowDebuffNum])
                        {
                            if (ACharacter* Character = UGameplayStatics::GetPlayerCharacter(GetWorld(), 0))
                            {
                                if (ASpartaCharacter* SpartaCharacter = Cast<ASpartaCharacter>(Character))
                                {
                                    TSet<FString> AllDebuff = SpartaCharacter->GetAllDebuff();
                                    //UE_LOG(LogTemp, Warning, TEXT("%d"),AllDebuff.Num());

                                    int32 Setcnt = 0;
                                    for (FString DebuffName : AllDebuff)
                                    {

                                        DebuffImage[Setcnt]->SetVisibility(ESlateVisibility::Visible);
                                        DebuffTime[Setcnt]->SetVisibility(ESlateVisibility::Visible);
                                        if (DebuffName == "Blind")
                                        {
                                            DebuffImage[Setcnt]->SetBrushFromTexture(BlindTexture2D);
                                            float DuringTime = GetWorldTimerManager().GetTimerRemaining(SpartaCharacter->GetBlindTimerHandle());
                                            DebuffTime[Setcnt]->SetPercent(FMath::Clamp(DuringTime / 15.0f, 0.0f, 1.0f));
                                        }
                                        if (DebuffName == "Slow")
                                        {
                                            DebuffImage[Setcnt]->SetBrushFromTexture(SlowTexture2D);
                                            float DuringTime = GetWorldTimerManager().GetTimerRemaining(SpartaCharacter->GetSlowTimerHandle());
                                            DebuffTime[Setcnt]->SetPercent(FMath::Clamp(DuringTime / 15.0f, 0.0f, 1.0f));
                                        }
                                        if (DebuffName == "Reverse")
                                        {
                                            DebuffImage[Setcnt]->SetBrushFromTexture(ReverseTexture2D);
                                            float DuringTime = GetWorldTimerManager().GetTimerRemaining(SpartaCharacter->GetReverseControllTimerHandle());
                                            DebuffTime[Setcnt]->SetPercent(FMath::Clamp(DuringTime / 10.0f, 0.0f, 1.0f));
                                        }
                                        Setcnt++;
                                    }
                                    for (int32 i = Setcnt; i < 3; i++)
                                    {
                                        DebuffImage[Setcnt]->SetVisibility(ESlateVisibility::Hidden);
                                        DebuffTime[Setcnt]->SetVisibility(ESlateVisibility::Hidden);
                                    }
                                }
                            }
                        }
                    }


                }





            }
        }
    }
}

