#include "UnitAttributeComponent.h"

UUnitAttributeComponent::UUnitAttributeComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void UUnitAttributeComponent::BeginPlay()
{
    Super::BeginPlay();

    CurrentHealth = MaxHealth;
    CurrentMana = MaxMana;
}