#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "SurvivalAttributes.h"
#include "SurvivalUnit.generated.h"

class UStaticMeshComponent;

UCLASS(Abstract, Blueprintable)
class MINISURVIVAL_API ASurvivalUnit : public ACharacter
{
    GENERATED_BODY()
public:
    ASurvivalUnit();
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Survival")
    TObjectPtr<USurvivalAttributes> Attributes;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Visuals")
    TObjectPtr<UStaticMeshComponent> Body;
    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Visuals")
    TObjectPtr<UStaticMeshComponent> Crest;
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Visuals")
    FLinearColor UnitColor = FLinearColor(.12f, .7f, .95f);
    UFUNCTION(BlueprintPure, Category="Survival")
    bool IsAlive() const { return Attributes && Attributes->IsAlive(); }
protected:
    virtual void BeginPlay() override;
    void RefreshVisualColor();
};
