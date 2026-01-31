// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "SpartaGameState.generated.h"

class UImage;
class UProgressBar;
/**
 *
 */
UCLASS()
class NBCPROJ2_API ASpartaGameState : public AGameState
{
    GENERATED_BODY()

public:
    ASpartaGameState();

    virtual void BeginPlay() override;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
    int32 score;

    UPROPERTY(VisibleAnywhere,BlueprintReadWrite,Category="Score")
    int32 SpawnedCoinCount;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
    int32 CollectedCoinCount;

    FTimerHandle LevelTimerHandle;
    FTimerHandle HUDUpdateHandle;
    FTimerHandle WaveTimerHandle;

    FTimerHandle Debuff1TimerHandle;
    FTimerHandle Debuff2TimerHandle;
    FTimerHandle Debuff3TimerHandle;



    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Level")
    float LevelDuration;

    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Level")
    int32 CurrentLevelIndex;
    UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Level")
    int32 MaxLevels;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
    TArray<FName> LevelMapNames;

    int32 NowWaveIndex;

    int32 RemainSpawnIndex;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    TArray<float> Limitedtime;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    TArray<int32> Spawnnum;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Wave")
    TArray<int32> SpawnItemAmount;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Wave")
    TArray<AActor*> WaveItem;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Texture2D")
    UTexture2D* BlindTexture2D;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Texture2D")
    UTexture2D* ReverseTexture2D;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Texture2D")
    UTexture2D* SlowTexture2D;


    UFUNCTION(BlueprintPure, Category = "Score")
    int32 GetScore() const;

    UFUNCTION(BlueprintCallable, Category = "Score")
    void AddScore(int32 Amount);

    UFUNCTION(BlueprintCallable, Category = "Level")
    void OnGameOver();

    void StartLevel();

    void OnLevelTimeUp();

    void EndLevel();

    void OnCoinCollected();
    void UpdateHUD();

    void SpawnRandomItemAmount(int32 Amount, FString VolumeName);
    void StartWave();
    void StartSpawn();

protected:
    float PastHealth;
    float Lerpfloat;
    float PastFixedHealth;

    TArray<UImage*> DebuffImage;
    TArray<UProgressBar*> DebuffTime;

    int32 NowDebuffNum;


};
