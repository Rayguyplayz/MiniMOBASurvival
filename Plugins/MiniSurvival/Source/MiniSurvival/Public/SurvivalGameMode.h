#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TimerManager.h"
#include "SurvivalGameMode.generated.h"

class ASurvivalHero;
class ASurvivalMonster;

UCLASS(Blueprintable)
class MINISURVIVAL_API ASurvivalGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ASurvivalGameMode();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves")
    TSubclassOf<ASurvivalMonster> MonsterClass;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="1"))
    float WaveInterval = 30.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="1"))
    float FirstWaveDelay = 3.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="1"))
    int32 StartingMonsters = 5;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="0"))
    int32 AddedMonstersPerWave = 2;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="1"))
    int32 MaxAliveMonsters = 80;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="100"))
    float MinSpawnDistance = 450.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="200"))
    float MaxSpawnDistance = 2400.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Waves", meta=(ClampMin="0"))
    int32 FirstEliteWave = 4;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Waves")
    int32 WaveNumber = 0;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Waves")
    int32 LastSpawnCount = 0;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Waves")
    bool bGameOver = false;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Waves")
    FString SpawnWarning;

    UFUNCTION(BlueprintPure, Category="Waves")
    float SecondsToNextWave() const;
    UFUNCTION(BlueprintPure, Category="Waves")
    float SurvivalSeconds() const;
    UFUNCTION(BlueprintPure, Category="Waves")
    int32 AliveMonsters() const;
    UFUNCTION(BlueprintImplementableEvent, Category="Survival Events")
    void OnWaveSpawned(int32 NewWave, int32 Spawned);
    UFUNCTION(BlueprintImplementableEvent, Category="Survival Events")
    void OnSurvivalEnded(int32 WaveReached, float SurvivalTime);

protected:
    virtual void BeginPlay() override;

private:
    FTimerHandle WaveTimer;
    float StartTime = 0.f;
    float EndTime = 0.f;
    void SpawnWave();
    bool SpawnOne(const ASurvivalHero* Hero, bool bElite);
};
