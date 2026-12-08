#include "MovingPlatform.h"
#include "Components/StaticMeshComponent.h"
#include "Camera/CameraComponent.h"
#include "UObject/ConstructorHelpers.h"

AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	PlatformMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PlatformMesh"));
	PlatformMesh->SetupAttachment(SceneRoot);
	PlatformMesh->SetRelativeScale3D(FVector(3.0f, 3.0f, 0.2f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	if (CubeMesh.Succeeded())
	{
		PlatformMesh->SetStaticMesh(CubeMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (ShapeMaterial.Succeeded())
	{
		PlatformMesh->SetMaterial(0, ShapeMaterial.Object);
	}

	FocusCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FocusCamera"));
	FocusCamera->SetupAttachment(SceneRoot);
	FocusCamera->SetRelativeLocation(FVector(-800.0f, 0.0f, 500.0f));
	FocusCamera->SetRelativeRotation(FRotator(-25.0f, 0.0f, 0.0f));
}

void AMovingPlatform::BeginPlay()
{
	StartLocation = PlatformMesh->GetRelativeLocation();

	Super::BeginPlay();
}

void AMovingPlatform::OnActivationChanged(bool bNewActive, bool bInstant)
{
	bActive = bNewActive;
	TargetAlpha = bNewActive ? 1.0f : 0.0f;
	WaitRemaining = 0.0f;

	if (bInstant && !(bLoopWhileActive && bNewActive))
	{
		CurrentAlpha = TargetAlpha;
		ApplyPosition();
		return;
	}

	SetActorTickEnabled(true);
}

void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (WaitRemaining > 0.0f)
	{
		WaitRemaining -= DeltaTime;
		return;
	}

	CurrentAlpha = FMath::FInterpConstantTo(CurrentAlpha, TargetAlpha, DeltaTime, 1.0f / MoveTime);
	ApplyPosition();

	if (!FMath::IsNearlyEqual(CurrentAlpha, TargetAlpha))
	{
		return;
	}

	if (bLoopWhileActive && bActive)
	{
		TargetAlpha = 1.0f - TargetAlpha;
		WaitRemaining = WaitTime;
		return;
	}

	SetActorTickEnabled(false);
}

void AMovingPlatform::ApplyPosition()
{
	const float Eased = FMath::InterpEaseInOut(0.0f, 1.0f, CurrentAlpha, 2.0f);
	PlatformMesh->SetRelativeLocation(StartLocation + EndOffset * Eased);
}