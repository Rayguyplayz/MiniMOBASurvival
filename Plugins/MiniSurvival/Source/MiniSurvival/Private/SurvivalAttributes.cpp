#include "SurvivalAttributes.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

USurvivalAttributes::USurvivalAttributes()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void USurvivalAttributes::BeginPlay()
{
    Super::BeginPlay();
    Initialize(BaseStats);
}

void USurvivalAttributes::Initialize(const FSurvivalStats& InStats)
{
    Stats = InStats;
    Stats.MaxHealth = FMath::Max(1.f, Stats.MaxHealth);
    Stats.MaxMana = FMath::Max(0.f, Stats.MaxMana);
    Health = Stats.MaxHealth;
    Mana = Stats.MaxMana;
    ApplyMovement();
}

float USurvivalAttributes::ReceiveDamage(float RawDamage, bool bMagic)
{
    if (!IsAlive() || RawDamage <= 0.f) return 0.f;
    const float Resistance = FMath::Max(0.f, bMagic ? Stats.MagicResistance : Stats.Armor);
    const float Actual = FMath::Min(Health, RawDamage * 100.f / (100.f + Resistance));
    Health = FMath::Max(0.f, Health - Actual);
    return Actual;
}

void USurvivalAttributes::Heal(float Amount)
{
    if (IsAlive()) Health = FMath::Clamp(Health + FMath::Max(0.f, Amount), 0.f, Stats.MaxHealth);
}

bool USurvivalAttributes::SpendMana(float Amount)
{
    if (!IsAlive() || Amount < 0.f || Mana < Amount) return false;
    Mana -= Amount;
    return true;
}

void USurvivalAttributes::RestoreMana(float Amount)
{
    if (IsAlive()) Mana = FMath::Clamp(Mana + FMath::Max(0.f, Amount), 0.f, Stats.MaxMana);
}

void USurvivalAttributes::ApplyLevelGrowth(const FSurvivalStats& Growth)
{
    if (!IsAlive()) return;
    Stats.MaxHealth = FMath::Max(1.f, Stats.MaxHealth + Growth.MaxHealth);
    Stats.MaxMana = FMath::Max(0.f, Stats.MaxMana + Growth.MaxMana);
    Health = FMath::Clamp(Health + FMath::Max(0.f, Growth.MaxHealth), 0.f, Stats.MaxHealth);
    Mana = FMath::Clamp(Mana + FMath::Max(0.f, Growth.MaxMana), 0.f, Stats.MaxMana);
    Stats.AttackDamage = FMath::Max(0.f, Stats.AttackDamage + Growth.AttackDamage);
    Stats.AttackSpeed = FMath::Max(.1f, Stats.AttackSpeed + Growth.AttackSpeed);
    Stats.AttackRange = FMath::Max(100.f, Stats.AttackRange + Growth.AttackRange);
    Stats.Armor = FMath::Max(0.f, Stats.Armor + Growth.Armor);
    Stats.MagicResistance = FMath::Max(0.f, Stats.MagicResistance + Growth.MagicResistance);
    Stats.MovementSpeed = FMath::Max(0.f, Stats.MovementSpeed + Growth.MovementSpeed);
    ApplyMovement();
}

void USurvivalAttributes::ApplyMovement()
{
    if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
        Character->GetCharacterMovement()->MaxWalkSpeed = Stats.MovementSpeed;
}
