#include "SurvivalGameMode.h"
#include "SurvivalHero.h"
#include "SurvivalMonster.h"
#include "SurvivalPlayerController.h"
#include "SurvivalHUD.h"
#include "Components/CapsuleComponent.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"

ASurvivalGameMode::ASurvivalGameMode()
{
    PrimaryActorTick.bCanEverTick = true;
    DefaultPawnClass = ASurvivalHero::StaticClass();
    PlayerControllerClass = ASurvivalPlayerController::StaticClass();
    HUDClass = ASurvivalHUD::StaticClass();
    MonsterClass = ASurvivalMonster::StaticClass();
}

void ASurvivalGameMode::BeginPlay()
{
    Super::BeginPlay();
    StartTime = GetWorld()->GetTimeSeconds();
    GetWorldTimerManager().SetTimer(WaveTimer, this, &ASurvivalGameMode::SpawnWave,
        FMath::Max(1.f, WaveInterval), true, FMath::Max(1.f, FirstWaveDelay));
}

void ASurvivalGameMode::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    const ASurvivalHero* Hero = Cast<ASurvivalHero>(UGameplayStatics::GetPlayerPawn(this, 0));
    if (!bGameOver && Hero && !Hero->IsAlive())
    {
        bGameOver = true;
        EndTime = GetWorld()->GetTimeSeconds();
        GetWorldTimerManager().ClearTimer(WaveTimer);
        OnSurvivalEnded(WaveNumber, EndTime - StartTime);
    }
}

float ASurvivalGameMode::SecondsToNextWave() const
{
    return bGameOver ? 0.f : FMath::Max(0.f, GetWorld()->GetTimerManager().GetTimerRemaining(WaveTimer));
}

float ASurvivalGameMode::SurvivalSeconds() const
{
    return FMath::Max(0.f, (bGameOver ? EndTime : GetWorld()->GetTimeSeconds()) - StartTime);
}

int32 ASurvivalGameMode::AliveMonsters() const
{
    int32 Count = 0;
    for (TActorIterator<ASurvivalMonster> It(GetWorld()); It; ++It)
        if (It->IsAlive()) ++Count;
    return Count;
}

void ASurvivalGameMode::SpawnWave()
{
    ASurvivalHero* Hero = Cast<ASurvivalHero>(UGameplayStatics::GetPlayerPawn(this, 0));
    if (bGameOver || !Hero || !Hero->IsAlive()) return;
    ++WaveNumber;
    LastSpawnCount = 0;
    SpawnWarning.Reset();
    const int32 FreeSlots = FMath::Max(0, MaxAliveMonsters - AliveMonsters());
    const int32 Requested = FMath::Clamp(StartingMonsters + (WaveNumber - 1) * AddedMonstersPerWave, 1, 1000);
    const int32 Planned = FMath::Min(Requested, FreeSlots);
    if (Planned == 0) SpawnWarning = TEXT("Monster limit reached");
    else
    {
        for (int32 i = 0; i < Planned; ++i)
        {
            const bool bElite = FirstEliteWave > 0 && WaveNumber >= FirstEliteWave
                && (i == Planned - 1 || (WaveNumber >= 10 && i % 5 == 0));
            if (SpawnOne(Hero, bElite)) ++LastSpawnCount;
        }
        if (LastSpawnCount == 0) SpawnWarning = TEXT("No spawn points: check the Nav Mesh (P)");
        else if (LastSpawnCount < Planned) SpawnWarning = TEXT("Some spawn points blocked");
        else if (Planned < Requested) SpawnWarning = TEXT("Wave limited by monster cap");
    }
    OnWaveSpawned(WaveNumber, LastSpawnCount);
}

bool ASurvivalGameMode::SpawnOne(const ASurvivalHero* Hero, bool bElite)
{
    if (!MonsterClass) return false;
    UNavigationSystemV1* Nav = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    if (!Nav) return false;
    FNavLocation PlayerNav;
    if (!Nav->ProjectPointToNavigation(Hero->GetActorLocation(), PlayerNav, FVector(200.f, 200.f, 350.f))) return false;
    const float Height = MonsterClass.GetDefaultObject()->GetCapsuleComponent()->GetScaledCapsuleHalfHeight();
    for (int32 Attempt = 0; Attempt < 18; ++Attempt)
    {
        FNavLocation Point;
        if (!Nav->GetRandomReachablePointInRadius(PlayerNav.Location, FMath::Max(MaxSpawnDistance, MinSpawnDistance + 10.f), Point)) continue;
        if (FVector::Dist2D(PlayerNav.Location, Point.Location) < MinSpawnDistance) continue;
        const FVector Position = Point.Location + FVector(0.f, 0.f, Height + 3.f);
        FActorSpawnParameters Params;
        Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::DontSpawnIfColliding;
        ASurvivalMonster* Enemy = GetWorld()->SpawnActor<ASurvivalMonster>(MonsterClass, Position, FRotator::ZeroRotator, Params);
        if (!Enemy) continue;
        Enemy->InitializeForWave(WaveNumber, bElite);
        return true;
    }
    return false;
}
