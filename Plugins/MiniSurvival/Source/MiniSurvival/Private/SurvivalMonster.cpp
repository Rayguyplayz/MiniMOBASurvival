#include "SurvivalMonster.h"
#include "SurvivalHero.h"
#include "AIController.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "DrawDebugHelpers.h"

ASurvivalMonster::ASurvivalMonster()
{
    PrimaryActorTick.bCanEverTick = true;
    UnitColor = FLinearColor(.95f, .15f, .11f);
    AIControllerClass = AAIController::StaticClass();
    AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
    Attributes->BaseStats.MaxHealth = 125.f;
    Attributes->BaseStats.MaxMana = 0.f;
    Attributes->BaseStats.AttackDamage = 24.f;
    Attributes->BaseStats.AttackSpeed = .65f;
    Attributes->BaseStats.AttackRange = 160.f;
    Attributes->BaseStats.Armor = 5.f;
    Attributes->BaseStats.MagicResistance = 5.f;
    Attributes->BaseStats.MovementSpeed = 260.f;
    Body->SetRelativeScale3D(FVector(.68f, .68f, .95f));
    Crest->SetRelativeScale3D(FVector(.45f, .45f, .45f));
}

void ASurvivalMonster::InitializeForWave(int32 Wave, bool bElite)
{
    const float W = FMath::Max(0, Wave - 1);
    FSurvivalStats Scaled = Attributes->BaseStats;
    Scaled.MaxHealth *= 1.f + .12f * W;
    Scaled.AttackDamage *= 1.f + .10f * W;
    Scaled.MovementSpeed = FMath::Min(385.f, Scaled.MovementSpeed + W * 3.f);
    XPReward += 2 * FMath::Max(0, Wave - 1);
    if (bElite)
    {
        Scaled.MaxHealth *= 2.1f;
        Scaled.AttackDamage *= 1.5f;
        Scaled.MovementSpeed *= .9f;
        XPReward *= 2;
        UnitColor = FLinearColor(.8f, .23f, .92f);
        Body->SetRelativeScale3D(Body->GetRelativeScale3D() * 1.14f);
        RefreshVisualColor();
    }
    Attributes->Initialize(Scaled);
}

void ASurvivalMonster::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!IsAlive()) return;
    AAIController* AI = Cast<AAIController>(GetController());
    ASurvivalHero* Hero = Cast<ASurvivalHero>(UGameplayStatics::GetPlayerPawn(this, 0));
    if (!Hero || !Hero->IsAlive())
    {
        if (AI) AI->StopMovement();
        return;
    }
    const float Now = GetWorld()->GetTimeSeconds();
    const float Distance = FVector::Dist2D(GetActorLocation(), Hero->GetActorLocation());
    bool bCanAttack = Distance <= Attributes->Stats.AttackRange
        && FMath::Abs(GetActorLocation().Z - Hero->GetActorLocation().Z) <= 200.f;
    if (bCanAttack)
    {
        FHitResult Hit;
        FCollisionQueryParams Query(SCENE_QUERY_STAT(SurvivalEnemyAttack), false, this);
        if (GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), Hero->GetActorLocation(), ECC_Visibility, Query)
            && Hit.GetActor() != Hero) bCanAttack = false;
    }
    if (bCanAttack)
    {
        if (AI) AI->StopMovement();
        if (Now >= NextAttackAt)
        {
            NextAttackAt = Now + 1.f / FMath::Max(.1f, Attributes->Stats.AttackSpeed);
            DrawDebugLine(GetWorld(), GetActorLocation(), Hero->GetActorLocation(), FColor::Red, false, .12f, 0, 3.f);
            Hero->TakeMonsterDamage(Attributes->Stats.AttackDamage);
        }
    }
    else if (AI && Now >= NextMoveAt)
    {
        NextMoveAt = Now + FMath::Max(.1f, MovementUpdateInterval);
        AI->MoveToActor(Hero, FMath::Max(5.f, Attributes->Stats.AttackRange - 100.f), true);
    }
}

void ASurvivalMonster::ReceiveChampionHit(ASurvivalHero* Source, float Damage, bool bMagic)
{
    if (bDeathHandled || !IsAlive()) return;
    const float Actual = Attributes->ReceiveDamage(Damage, bMagic);
    OnMonsterHit(Actual);
    if (!IsAlive())
    {
        bDeathHandled = true;
        if (IsValid(Source)) Source->GrantKill(XPReward);
        if (AAIController* AI = Cast<AAIController>(GetController())) AI->StopMovement();
        GetCharacterMovement()->DisableMovement();
        SetActorEnableCollision(false);
        SetActorTickEnabled(false);
        SetActorHiddenInGame(true);
        OnMonsterDeath();
        SetLifeSpan(.2f);
    }
}
