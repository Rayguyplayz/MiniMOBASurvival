#include "SurvivalHero.h"
#include "SurvivalMonster.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "NavigationSystem.h"
#include "Engine/World.h"
#include "CollisionQueryParams.h"
#include "EngineUtils.h"
#include "DrawDebugHelpers.h"

ASurvivalHero::ASurvivalHero()
{
    PrimaryActorTick.bCanEverTick = true;
    UnitColor = FLinearColor(.05f, .65f, .95f);
    CameraArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraArm"));
    CameraArm->SetupAttachment(RootComponent);
    CameraArm->SetUsingAbsoluteRotation(true);
    CameraArm->SetRelativeRotation(FRotator(-56.f, -45.f, 0.f));
    CameraArm->TargetArmLength = 1150.f;
    CameraArm->bDoCollisionTest = false;
    CameraArm->bUsePawnControlRotation = false;
    Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
    Camera->SetupAttachment(CameraArm, USpringArmComponent::SocketName);
    Camera->bUsePawnControlRotation = false;

    PerLevelGrowth.MaxHealth = 90.f;
    PerLevelGrowth.MaxMana = 40.f;
    PerLevelGrowth.AttackDamage = 4.f;
    PerLevelGrowth.AttackSpeed = .02f;
    PerLevelGrowth.AttackRange = 0.f;
    PerLevelGrowth.Armor = 4.f;
    PerLevelGrowth.MagicResistance = 2.f;
    PerLevelGrowth.MovementSpeed = 0.f;

    auto AddAbility = [this](const TCHAR* Name, float Cost, float CD, float Range, float Radius, float Power, float Scaling)
    {
        FSurvivalAbilitySpec& A = Abilities.AddDefaulted_GetRef();
        A.Name = Name; A.ManaCost = Cost; A.Cooldown = CD; A.Range = Range;
        A.Radius = Radius; A.BasePower = Power; A.AttackScaling = Scaling;
    };
    AddAbility(TEXT("Power strike"), 30.f, 4.f, 0.f, 0.f, 40.f, .50f);
    AddAbility(TEXT("Second wind"), 45.f, 9.f, 0.f, 0.f, 85.f, 0.f);
    AddAbility(TEXT("Phase step"), 35.f, 7.f, 400.f, 0.f, 0.f, 0.f);
    AddAbility(TEXT("Starfall"), 90.f, 25.f, 0.f, 650.f, 165.f, 1.25f);
}

void ASurvivalHero::BeginPlay()
{
    Super::BeginPlay();
    AbilityReadyAt.Init(0.f, 4);
}

void ASurvivalHero::Tick(float DeltaSeconds)
{
    Super::Tick(DeltaSeconds);
    if (!IsAlive()) return;
    Attributes->RestoreMana(ManaRegenPerSecond * DeltaSeconds);
    Attributes->Heal(HealthRegenPerSecond * DeltaSeconds);
}

int32 ASurvivalHero::XPRequired() const
{
    return FMath::Max(1, BaseXPRequired + (Level - 1) * XPIncreasePerLevel);
}

void ASurvivalHero::GrantKill(int32 XPReward)
{
    if (!IsAlive()) return;
    ++Kills;
    XP += FMath::Max(0, XPReward);
    while (XP >= XPRequired())
    {
        XP -= XPRequired();
        ++Level;
        Attributes->ApplyLevelGrowth(PerLevelGrowth);
        OnChampionLevelUp(Level);
        ShowNotice(FString::Printf(TEXT("LEVEL UP  %d"), Level), 2.7f);
    }
}

void ASurvivalHero::TakeMonsterDamage(float Damage)
{
    if (!IsAlive()) return;
    Attributes->ReceiveDamage(Damage, false);
    if (!IsAlive())
    {
        if (AController* C = GetController()) C->StopMovement();
        GetCharacterMovement()->DisableMovement();
        OnChampionDeath();
    }
}

bool ASurvivalHero::TryBasicAttack(ASurvivalMonster* Target)
{
    if (!IsAlive() || !IsValid(Target) || !Target->IsAlive()) return false;
    const float Now = GetWorld()->GetTimeSeconds();
    if (Now < NextAttackAt || FVector::Dist2D(GetActorLocation(), Target->GetActorLocation()) > Attributes->Stats.AttackRange
        || FMath::Abs(GetActorLocation().Z - Target->GetActorLocation().Z) > 220.f) return false;
    FHitResult Hit;
    FCollisionQueryParams Query(SCENE_QUERY_STAT(SurvivalBasicAttack), false, this);
    const bool bBlocked = GetWorld()->LineTraceSingleByChannel(Hit, GetActorLocation(), Target->GetActorLocation(), ECC_Visibility, Query);
    if (bBlocked && Hit.GetActor() != Target) return false;
    NextAttackAt = Now + 1.f / FMath::Max(.1f, Attributes->Stats.AttackSpeed);
    const FVector Direction = Target->GetActorLocation() - GetActorLocation();
    SetActorRotation(FRotator(0.f, Direction.Rotation().Yaw, 0.f));
    const bool bEmpowered = EmpoweredAttackRemaining() > 0.f;
    const float Damage = Attributes->Stats.AttackDamage + (bEmpowered ? EmpoweredAttackBonus : 0.f);
    if (bEmpowered)
    {
        // Only a valid, in-range, unobstructed basic attack consumes the charge.
        // Consume before delivering damage, so callbacks cannot reuse it.
        EmpoweredAttackExpiresAt = 0.f;
        EmpoweredAttackBonus = 0.f;
        ShowNotice(TEXT("Power strike!"));
    }
    DrawDebugLine(GetWorld(), GetActorLocation(), Target->GetActorLocation(),
        bEmpowered ? FColor(255, 190, 45) : FColor::Cyan, false,
        bEmpowered ? .45f : .15f, 0, bEmpowered ? 12.f : 5.f);
    // Both the normal attack and the bonus are physical damage.
    Target->ReceiveChampionHit(this, Damage, false);
    return true;
}

float ASurvivalHero::CooldownRemaining(int32 Slot) const
{
    return AbilityReadyAt.IsValidIndex(Slot) && GetWorld()
        ? FMath::Max(0.f, AbilityReadyAt[Slot] - GetWorld()->GetTimeSeconds()) : 0.f;
}

float ASurvivalHero::EmpoweredAttackRemaining() const
{
    return GetWorld() && IsAlive()
        ? FMath::Max(0.f, EmpoweredAttackExpiresAt - GetWorld()->GetTimeSeconds()) : 0.f;
}

bool ASurvivalHero::CastAbility(int32 Slot, FVector AimPoint)
{
    if (!IsAlive() || Slot < 0 || Slot > 3 || !Abilities.IsValidIndex(Slot) || !AbilityReadyAt.IsValidIndex(Slot))
        return false;
    const FSurvivalAbilitySpec& A = Abilities[Slot];
    if (Slot == 0 && EmpoweredAttackRemaining() > 0.f)
    { ShowNotice(TEXT("Power strike already armed")); return false; }
    if (CooldownRemaining(Slot) > 0.f) { ShowNotice(TEXT("Ability cooling down")); return false; }
    if (Attributes->Mana < A.ManaCost) { ShowNotice(TEXT("Not enough mana")); return false; }

    const FVector Origin = GetActorLocation();
    FVector Delta = AimPoint - Origin;
    Delta.Z = 0.f;
    if (Delta.SizeSquared() > FMath::Square(A.Range)) Delta = Delta.GetClampedToMaxSize(A.Range);
    FVector Target = Origin + Delta;
    const float Damage = FMath::Max(0.f, A.BasePower + A.AttackScaling * Attributes->Stats.AttackDamage);

    // Validate a navigable endpoint before spending mana for the dash.
    if (Slot == 2)
    {
        if (Delta.SizeSquared() < FMath::Square(25.f)) { ShowNotice(TEXT("Aim farther away")); return false; }
        FNavLocation NavTarget;
        UNavigationSystemV1* Nav = FNavigationSystem::GetCurrent<UNavigationSystemV1>(GetWorld());
        if (!Nav || !Nav->ProjectPointToNavigation(Target, NavTarget, FVector(70.f, 70.f, 230.f)))
        { ShowNotice(TEXT("No valid dash destination")); return false; }
        Target = NavTarget.Location + FVector(0.f, 0.f, GetCapsuleComponent()->GetScaledCapsuleHalfHeight() + 2.f);
    }

    if (!Attributes->SpendMana(FMath::Max(0.f, A.ManaCost))) return false;
    AbilityReadyAt[Slot] = GetWorld()->GetTimeSeconds() + FMath::Max(.1f, A.Cooldown);
    switch (Slot)
    {
    case 0:
        // Reset the basic attack timer immediately; the next successful
        // basic attack consumes the stored bonus, even without a current target.
        NextAttackAt = GetWorld()->GetTimeSeconds();
        EmpoweredAttackExpiresAt = NextAttackAt + FMath::Max(.1f, EmpoweredAttackDuration);
        EmpoweredAttackBonus = Damage;
        Target = Origin;
        DrawDebugSphere(GetWorld(), Origin, 105.f, 16, FColor(255, 190, 45), false, .35f, 0, 3.f);
        break;
    case 1:
        Attributes->Heal(Damage + Attributes->Stats.MaxHealth * .08f);
        DrawDebugSphere(GetWorld(), Origin, 105.f, 16, FColor::Green, false, .7f, 0, 4.f);
        break;
    case 2:
        if (AController* C = GetController()) C->StopMovement();
        GetCharacterMovement()->StopMovementImmediately();
        SetActorLocation(Target, true);
        DrawDebugLine(GetWorld(), Origin, GetActorLocation(), FColor::Blue, false, .7f, 0, 9.f);
        break;
    case 3:
        DamageEnemiesInRadius(Origin, A.Radius, Damage);
        DrawDebugSphere(GetWorld(), Origin, A.Radius, 32, FColor::Orange, false, .8f, 0, 4.f);
        break;
    default: return false;
    }
    ShowNotice(A.Name);
    OnAbilityCast(Slot, Target);
    return true;
}

void ASurvivalHero::DamageEnemiesInRadius(FVector Center, float Radius, float Damage)
{
    // Snapshot the targets before applying damage (damage can destroy actors).
    TArray<ASurvivalMonster*> Targets;
    for (TActorIterator<ASurvivalMonster> It(GetWorld()); It; ++It)
    {
        ASurvivalMonster* Enemy = *It;
        if (Enemy->IsAlive() && FVector::Dist2D(Center, Enemy->GetActorLocation()) <= Radius
            && FMath::Abs(Center.Z - Enemy->GetActorLocation().Z) <= 230.f)
            Targets.Add(Enemy);
    }
    for (ASurvivalMonster* Enemy : Targets)
        if (IsValid(Enemy) && Enemy->IsAlive()) Enemy->ReceiveChampionHit(this, Damage, true);
}

void ASurvivalHero::ShowNotice(const FString& Message, float Seconds)
{
    CombatNotice = Message;
    NoticeUntil = GetWorld()->GetTimeSeconds() + Seconds;
}
