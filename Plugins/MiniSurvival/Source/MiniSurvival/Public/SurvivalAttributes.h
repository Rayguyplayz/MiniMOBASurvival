#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "SurvivalAttributes.generated.h"

USTRUCT(BlueprintType)
struct MINISURVIVAL_API FSurvivalStats
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Health", meta=(ClampMin="1"))
    float MaxHealth = 600.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Mana", meta=(ClampMin="0"))
    float MaxMana = 300.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Offense", meta=(ClampMin="0"))
    float AttackDamage = 60.f;
    // Attacks per second.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Offense", meta=(ClampMin="0.1"))
    float AttackSpeed = .7f;
    // Center-to-center distance, in Unreal units (cm).
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Offense", meta=(ClampMin="100"))
    float AttackRange = 200.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Defense", meta=(ClampMin="0"))
    float Armor = 30.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Defense", meta=(ClampMin="0"))
    float MagicResistance = 30.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement", meta=(ClampMin="0"))
    float MovementSpeed = 420.f;
};

UCLASS(ClassGroup=(Survival), meta=(BlueprintSpawnableComponent))
class MINISURVIVAL_API USurvivalAttributes : public UActorComponent
{
    GENERATED_BODY()
public:
    USurvivalAttributes();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Survival")
    FSurvivalStats BaseStats;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Survival")
    FSurvivalStats Stats;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Survival")
    float Health = 0.f;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Survival")
    float Mana = 0.f;

    UFUNCTION(BlueprintCallable, Category="Survival")
    void Initialize(const FSurvivalStats& InStats);
    UFUNCTION(BlueprintCallable, Category="Survival")
    float ReceiveDamage(float RawDamage, bool bMagic);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void Heal(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival")
    bool SpendMana(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void RestoreMana(float Amount);
    UFUNCTION(BlueprintCallable, Category="Survival")
    void ApplyLevelGrowth(const FSurvivalStats& Growth);
    UFUNCTION(BlueprintPure, Category="Survival")
    bool IsAlive() const { return Health > 0.f; }
    UFUNCTION(BlueprintPure, Category="Survival")
    float HealthFraction() const { return FMath::Clamp(Health / FMath::Max(1.f, Stats.MaxHealth), 0.f, 1.f); }
    UFUNCTION(BlueprintPure, Category="Survival")
    float ManaFraction() const { return FMath::Clamp(Mana / FMath::Max(1.f, Stats.MaxMana), 0.f, 1.f); }
protected:
    virtual void BeginPlay() override;
private:
    void ApplyMovement();
};
