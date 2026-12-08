
#include "GimmickDoor.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "UObject/ConstructorHelpers.h"

AGimmickDoor::AGimmickDoor()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false; 

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
	DoorMesh->SetupAttachment(SceneRoot);
	DoorMesh->SetRelativeScale3D(FVector(2.0f, 0.2f, 3.0f));
	DoorMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 150.0f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		DoorMesh->SetStaticMesh(CubeMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (ShapeMaterial.Succeeded())
	{
		DoorMesh->SetMaterial(0, ShapeMaterial.Object);
	}

	FocusCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FocusCamera"));
	FocusCamera->SetupAttachment(SceneRoot);
	FocusCamera->SetRelativeLocation(FVector(0.0f, -600.0f, 300.0f));
	FocusCamera->SetRelativeRotation(FRotator(-15.0f, 90.0f, 0.0f));
}

void AGimmickDoor::BeginPlay()
{
	ClosedLocation = DoorMesh->GetRelativeLocation();

	Super::BeginPlay();
}

void AGimmickDoor::OnActivationChanged(bool bNewActive, bool bInstant)
{
	TargetAlpha = bNewActive ? 1.0f : 0.0f;

	if (bInstant)
	{
		CurrentAlpha = TargetAlpha;
		ApplyDoorPosition();
		return;
	}

	SetActorTickEnabled(true);
}

void AGimmickDoor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	CurrentAlpha = FMath::FInterpConstantTo(CurrentAlpha, TargetAlpha, DeltaTime, 1.0f / MoveTime);
	ApplyDoorPosition();

	if (FMath::IsNearlyEqual(CurrentAlpha, TargetAlpha))
	{
		SetActorTickEnabled(false);
	}
}

void AGimmickDoor::ApplyDoorPosition()
{
	const float Eased = FMath::InterpEaseInOut(0.0f, 1.0f, CurrentAlpha, 2.0f);
	DoorMesh->SetRelativeLocation(ClosedLocation + OpenOffset * Eased);
}