#include "SurvivalUnit.h"
#include "Components/CapsuleComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "UObject/ConstructorHelpers.h"

ASurvivalUnit::ASurvivalUnit()
{
    PrimaryActorTick.bCanEverTick = false;
    GetCapsuleComponent()->InitCapsuleSize(42.f, 88.f);
    GetCapsuleComponent()->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
    bUseControllerRotationYaw = false;
    GetCharacterMovement()->bOrientRotationToMovement = true;
    GetCharacterMovement()->RotationRate = FRotator(0.f, 720.f, 0.f);
    GetCharacterMovement()->MaxWalkSpeed = 420.f;
    Attributes = CreateDefaultSubobject<USurvivalAttributes>(TEXT("Attributes"));

    Body = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Body"));
    Body->SetupAttachment(GetCapsuleComponent());
    Body->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Body->SetRelativeLocation(FVector(0.f, 0.f, -22.f));
    Body->SetRelativeScale3D(FVector(.65f, .65f, 1.05f));

    Crest = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Crest"));
    Crest->SetupAttachment(GetCapsuleComponent());
    Crest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    Crest->SetRelativeLocation(FVector(0.f, 0.f, 43.f));
    Crest->SetRelativeScale3D(FVector(.52f, .52f, .52f));

    static ConstructorHelpers::FObjectFinder<UStaticMesh> Cylinder(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
    static ConstructorHelpers::FObjectFinder<UStaticMesh> Sphere(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
    static ConstructorHelpers::FObjectFinder<UMaterialInterface> Material(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
    if (Cylinder.Succeeded()) Body->SetStaticMesh(Cylinder.Object);
    if (Sphere.Succeeded()) Crest->SetStaticMesh(Sphere.Object);
    if (Material.Succeeded())
    {
        Body->SetMaterial(0, Material.Object);
        Crest->SetMaterial(0, Material.Object);
    }
}

void ASurvivalUnit::BeginPlay()
{
    Super::BeginPlay();
    RefreshVisualColor();
}

void ASurvivalUnit::RefreshVisualColor()
{
    if (UMaterialInstanceDynamic* Mat = Body->CreateDynamicMaterialInstance(0))
        Mat->SetVectorParameterValue(TEXT("Color"), UnitColor);
    if (UMaterialInstanceDynamic* Mat = Crest->CreateDynamicMaterialInstance(0))
        Mat->SetVectorParameterValue(TEXT("Color"), FMath::Lerp(UnitColor, FLinearColor::White, .45f));
}
