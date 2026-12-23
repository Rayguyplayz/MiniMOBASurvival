#pragma once

#include "CoreMinimal.h"
#include "SurvivalUnit.h"
#include "SurvivalHero.generated.h"

class USpringArmComponent;
class UCameraComponent;
class ASurvivalMonster;

USTRUCT(BlueprintType)
struct MINISURVIVAL_API FSurvivalAbilitySpec
{
    GENERATED_BODY()
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability")
    FString Name;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability", meta=(ClampMin="0"))
    float ManaCost = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability", meta=(ClampMin="0.1"))
    float Cooldown = 1.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability", meta=(ClampMin="0"))
    float Range = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability", meta=(ClampMin="0"))
    float Radius = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability")
    float BasePower = 0.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Ability")
    float AttackScaling = 0.f;
};

UCLASS(Blueprintable)
class MINISURVIVAL_API ASurvivalHero : public ASurvivalUnit
{
    GENERATED_BODY()
public:
    ASurvivalHero();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<USpringArmComponent> CameraArm;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Camera")
    TObjectPtr<UCameraComponent> Camera;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Progression")
    FSurvivalStats PerLevelGrowth;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Progression", meta=(ClampMin="1"))
    int32 BaseXPRequired = 100;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Progression", meta=(ClampMin="0"))
    int32 XPIncreasePerLevel = 35;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Progression")
    int32 Level = 1;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Progression")
    int32 XP = 0;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Progression")
    int32 Kills = 0;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat", meta=(ClampMin="0"))
    float ManaRegenPerSecond = 8.f;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Combat", meta=(ClampMin="0"))
    float HealthRegenPerSecond = 1.5f;
    // Order is Q, W, E, R; the effect type is bound to slot.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abilities")
    TArray<FSurvivalAbilitySpec> Abilities;
    // Q empowers exactly one successful basic attack during this window.
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Abilities", meta=(ClampMin="0.1"))
    float EmpoweredAttackDuration = 4.f;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Combat")
    FString CombatNotice;
    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category="Combat")
    float NoticeUntil = 0.f;

    UFUNCTION(BlueprintPure, Category="Progression")
    int32 XPRequired() const;
    UFUNCTION(BlueprintCallable, Category="Progression")
    void GrantKill(int32 XPReward);
    UFUNCTION(BlueprintCallable, Category="Combat")
    void TakeMonsterDamage(float Damage);
    UFUNCTION(BlueprintCallable, Category="Combat")
    bool TryBasicAttack(ASurvivalMonster* Target);
    UFUNCTION(BlueprintPure, Category="Abilities")
    float CooldownRemaining(int32 Slot) const;
    UFUNCTION(BlueprintPure, Category="Abilities")
    float EmpoweredAttackRemaining() const;
    UFUNCTION(BlueprintCallable, Category="Abilities")
    bool CastAbility(int32 Slot, FVector AimPoint);
    UFUNCTION(BlueprintImplementableEvent, Category="Survival Events")
    void OnChampionLevelUp(int32 NewLevel);
    UFUNCTION(BlueprintImplementableEvent, Category="Survival Events")
    void OnAbilityCast(int32 Slot, FVector TargetPoint);
    UFUNCTION(BlueprintImplementableEvent, Category="Survival Events")
    void OnChampionDeath();
    void ShowNotice(const FString& Message, float Seconds = 1.8f);

protected:
    virtual void BeginPlay() override;
private:
    TArray<float> AbilityReadyAt;
    float NextAttackAt = 0.f;
    float EmpoweredAttackExpiresAt = 0.f;
    float EmpoweredAttackBonus = 0.f;
    void DamageEnemiesInRadius(FVector Center, float Radius, float Damage);
};
