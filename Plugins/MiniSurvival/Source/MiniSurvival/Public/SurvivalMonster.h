#pragma once

#include "CoreMinimal.h"
#include "SurvivalUnit.h"
#include "SurvivalMonster.generated.h"

class ASurvivalHero;

UCLASS(Blueprintable)
class MINISURVIVAL_API ASurvivalMonster : public ASurvivalUnit
{
    GENERATED_BODY()
public:
    ASurvivalMonster();
    virtual void Tick(float DeltaSeconds) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Monster")
    int32 XPReward = 25;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Monster")
    float MovementUpdateInterval = .25f;

    UFUNCTION(BlueprintCallable, Category="Monster")
    void InitializeForWave(int32 Wave, bool bElite);
    UFUNCTION(BlueprintCallable, Category="Monster")
    void ReceiveChampionHit(ASurvivalHero* Source, float Damage, bool bMagic);
    UFUNCTION(BlueprintImplementableEvent, Category="Monster Events")
    void OnMonsterHit(float Damage);
    UFUNCTION(BlueprintImplementableEvent, Category="Monster Events")
    void OnMonsterDeath();

private:
    float NextMoveAt = 0.f;
    float NextAttackAt = 0.f;
    bool bDeathHandled = false;
};
