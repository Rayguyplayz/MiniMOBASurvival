#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "SurvivalPlayerController.generated.h"

class ASurvivalHero;
class ASurvivalMonster;

UCLASS(Blueprintable)
class MINISURVIVAL_API ASurvivalPlayerController : public APlayerController
{
    GENERATED_BODY()
public:
    ASurvivalPlayerController();
    virtual void Tick(float DeltaSeconds) override;

    UFUNCTION(BlueprintPure, Category="Survival")
    ASurvivalMonster* GetAttackTarget() const;

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;
private:
    TWeakObjectPtr<ASurvivalMonster> AttackTarget;
    bool bHoldGroundMove = false;
    float NextMoveUpdate = 0.f;
    float NextChaseUpdate = 0.f;
    bool CursorHit(FHitResult& Hit) const;
    FVector CursorAim() const;
    void RightPressed();
    void RightReleased();
    void MoveToCursor();
    void StopCommand();
    void CastQ();
    void CastW();
    void CastE();
    void CastR();
    void RestartIfDead();
};
