#include "GoalArea.h"
#include "ReticleHUD.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "UObject/ConstructorHelpers.h"

AGoalArea::AGoalArea()
{
	PrimaryActorTick.bCanEverTick = false;

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetBoxExtent(FVector(100.0f, 100.0f, 100.0f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = Trigger;

	GoalMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GoalMesh"));
	GoalMesh->SetupAttachment(Trigger);
	GoalMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -95.0f));
	GoalMesh->SetRelativeScale3D(FVector(2.0f, 2.0f, 0.1f));
	GoalMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	if (CylinderMesh.Succeeded())
	{
		GoalMesh->SetStaticMesh(CylinderMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (ShapeMaterial.Succeeded())
	{
		GoalMesh->SetMaterial(0, ShapeMaterial.Object);
	}
}

void AGoalArea::BeginPlay()
{
	Super::BeginPlay();

	if (UMaterialInstanceDynamic* Material = GoalMesh->CreateAndSetMaterialInstanceDynamic(0))
	{
		Material->SetVectorParameterValue(TEXT("Color"), GoalColor);
	}

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AGoalArea::OnTriggerBeginOverlap);
}

void AGoalArea::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (bCleared)
	{
		return;
	}

	APawn* Pawn = Cast<APawn>(OtherActor);
	if (Pawn == nullptr || !Pawn->IsPlayerControlled())
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(Pawn->GetController());
	if (PC == nullptr)
	{
		return;
	}

	bCleared = true;

	PC->SetIgnoreMoveInput(true);

	if (AReticleHUD* HUD = Cast<AReticleHUD>(PC->GetHUD()))
	{
		HUD->ShowGameClear();
	}
}