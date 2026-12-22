#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "UnitAttributeComponent.generated.h"

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class MINIMOBA_API UUnitAttributeComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    UUnitAttributeComponent();

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Health")
    float MaxHealth = 600.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Attributes|Health")
    float CurrentHealth = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Mana")
    float MaxMana = 300.0f;

    UPROPERTY(VisibleInstanceOnly, BlueprintReadOnly, Category = "Attributes|Mana")
    float CurrentMana = 0.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Offense")
    float AttackDamage = 60.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Offense")
    float AttackSpeed = 0.7f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Offense")
    float AttackRange = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Defense")
    float Armor = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Defense")
    float MagicResistance = 30.0f;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Attributes|Movement")
    float MovementSpeed = 350.0f;

protected:
    virtual void BeginPlay() override;
};