#include "SurvivalPlayerController.h"
#include "SurvivalHero.h"
#include "SurvivalMonster.h"
#include "Blueprint/AIBlueprintHelperLibrary.h"
#include "Components/InputComponent.h"
#include "CollisionQueryParams.h"
#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "InputCoreTypes.h"
#include "Kismet/GameplayStatics.h"
#include "NavigationSystem.h"

ASurvivalPlayerController::ASurvivalPlayerController()
{
    bShowMouseCursor = true;
    DefaultMouseCursor = EMouseCursor::Default;
    PrimaryActorTick.bCanEverTick = true;
}

ASurvivalMonster* ASurvivalPlayerController::GetAttackTarget() const
{
    return AttackTarget.Get();
}

void ASurvivalPlayerController::BeginPlay()
{
    Super::BeginPlay();
    FInputModeGameAndUI Mode;
    Mode.SetHideCursorDuringCapture(false);
    Mode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    SetInputMode(Mode);
    bShowMouseCursor = true;
}

void ASurvivalPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();
    if (!InputComponent) return;
    InputComponent->BindKey(EKeys::RightMouseButton, IE_Pressed, this, &ASurvivalPlayerController::RightPressed);
    InputComponent->BindKey(EKeys::RightMouseButton, IE_Released, this, &ASurvivalPlayerController::RightReleased);
    InputComponent->BindKey(EKeys::S, IE_Pressed, this, &ASurvivalPlayerController::StopCommand);
    InputComponent->BindKey(EKeys::Q, IE_Pressed, this, &ASurvivalPlayerController::CastQ);
    InputComponent->BindKey(EKeys::W, IE_Pressed, this, &ASurvivalPlayerController::CastW);
    InputComponent->BindKey(EKeys::E, IE_Pressed, this, &ASurvivalPlayerController::CastE);
    InputComponent->BindKey(EKeys::R, IE_Pressed, this, &ASurvivalPlayerController::CastR);
    InputComponent->BindKey(EKeys::Enter, IE_Pressed, this, &ASurvivalPlayerController::RestartIfDead);
}

bool ASurvivalPlayerController::CursorHit(FHitResult& Hit) const
{
    FVector WorldPos, WorldDir;
    if (!DeprojectMousePositionToWorld(WorldPos, WorldDir)) return false;
    FCollisionQueryParams Params(SCENE_QUERY_STAT(SurvivalCursor), false);
    if (GetPawn()) Params.AddIgnoredActor(GetPawn());
    return GetWorld()->LineTraceSingleByChannel(Hit, WorldPos, WorldPos + WorldDir * 50000.f, ECC_Visibility, Params);
}

FVector ASurvivalPlayerController::CursorAim() const
{
    FHitResult Hit;
    if (CursorHit(Hit)) return Hit.ImpactPoint;
    if (GetPawn()) return GetPawn()->GetActorLocation() + GetPawn()->GetActorForwardVector() * 300.f;
    return FVector::ZeroVector;
}

void ASurvivalPlayerController::RightPressed()
{
    ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn());
    if (!Hero || !Hero->IsAlive()) return;
    FHitResult Hit;
    if (!CursorHit(Hit)) return;
    if (ASurvivalMonster* Enemy = Cast<ASurvivalMonster>(Hit.GetActor()); Enemy && Enemy->IsAlive())
    {
        AttackTarget = Enemy;
        bHoldGroundMove = false;
        NextChaseUpdate = 0.f;
    }
    else
    {
        AttackTarget.Reset();
        bHoldGroundMove = true;
        MoveToCursor();
    }
}

void ASurvivalPlayerController::RightReleased()
{
    bHoldGroundMove = false;
}

void ASurvivalPlayerController::MoveToCursor()
{
    if (!GetPawn()) return;
    FHitResult Hit;
    if (!CursorHit(Hit) || Cast<ASurvivalMonster>(Hit.GetActor())) return;
    FNavLocation Point;
    UNavigationSystemV1* Nav = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
    if (Nav && Nav->ProjectPointToNavigation(Hit.ImpactPoint, Point, FVector(100.f, 100.f, 250.f)))
        UAIBlueprintHelperLibrary::SimpleMoveToLocation(this, Point.Location);
}

void ASurvivalPlayerController::StopCommand()
{
    AttackTarget.Reset();
    bHoldGroundMove = false;
    StopMovement();
    if (ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn()))
        Hero->GetCharacterMovement()->StopMovementImmediately();
}

void ASurvivalPlayerController::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn());
    if (!Hero || !Hero->IsAlive()) return;
    const float Now = GetWorld()->GetTimeSeconds();
    if (bHoldGroundMove && Now >= NextMoveUpdate)
    {
        NextMoveUpdate = Now + .12f;
        MoveToCursor();
    }

    ASurvivalMonster* Target = AttackTarget.Get();
    if (Target && Target->IsAlive())
    {
        float Dist = FVector::Dist2D(Hero->GetActorLocation(), Target->GetActorLocation());
        bool bInRange = Dist <= Hero->Attributes->Stats.AttackRange
            && FMath::Abs(Hero->GetActorLocation().Z - Target->GetActorLocation().Z) < 220.f;
        if (bInRange)
        {
            FHitResult Obstacle;
            FCollisionQueryParams Params(SCENE_QUERY_STAT(SurvivalChase), false, Hero);
            if (GetWorld()->LineTraceSingleByChannel(Obstacle, Hero->GetActorLocation(), Target->GetActorLocation(), ECC_Visibility, Params)
                && Obstacle.GetActor() != Target) bInRange = false;
        }
        if (bInRange)
        {
            StopMovement();
            Hero->TryBasicAttack(Target);
        }
        else if (Now >= NextChaseUpdate)
        {
            NextChaseUpdate = Now + .2f;
            UAIBlueprintHelperLibrary::SimpleMoveToActor(this, Target);
        }
    }
    else if (AttackTarget.IsStale() || Target)
    {
        AttackTarget.Reset();
        StopMovement();
    }
}

void ASurvivalPlayerController::CastQ()
{
    if (ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn()))
    {
        // Q is a self-buff, not a cursor-targeted spell. If the selected
        // enemy is already in range, take the reset attack immediately.
        if (Hero->CastAbility(0, Hero->GetActorLocation()))
        {
            if (Hero->TryBasicAttack(AttackTarget.Get()))
            {
                StopMovement();
                Hero->GetCharacterMovement()->StopMovementImmediately();
            }
        }
    }
}
void ASurvivalPlayerController::CastW()
{
    if (ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn())) Hero->CastAbility(1, CursorAim());
}
void ASurvivalPlayerController::CastE()
{
    if (ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn()); Hero && Hero->CastAbility(2, CursorAim()))
        StopCommand();
}
void ASurvivalPlayerController::CastR()
{
    if (ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn())) Hero->CastAbility(3, CursorAim());
}

void ASurvivalPlayerController::RestartIfDead()
{
    if (const ASurvivalHero* Hero = Cast<ASurvivalHero>(GetPawn()); Hero && !Hero->IsAlive())
        UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this, true)));
}
