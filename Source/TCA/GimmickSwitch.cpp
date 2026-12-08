

#include "GimmickSwitch.h"
#include "GimmickInterface.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

AGimmickSwitch::AGimmickSwitch()
{
	PrimaryActorTick.bCanEverTick = false;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("SceneRoot"));
	RootComponent = SceneRoot;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> ShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(SceneRoot);
	BaseMesh->SetRelativeScale3D(FVector(0.3f, 0.3f, 0.05f));
	BaseMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 2.5f));
	if (CubeMesh.Succeeded())
	{
		BaseMesh->SetStaticMesh(CubeMesh.Object);
	}

	ButtonMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ButtonMesh"));
	ButtonMesh->SetupAttachment(SceneRoot);
	ButtonMesh->SetRelativeScale3D(FVector(0.15f, 0.15f, 0.05f));
	ButtonMesh->SetRelativeLocation(FVector(0.0f, 0.0f, 7.5f));
	ButtonMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if (CylinderMesh.Succeeded())
	{
		ButtonMesh->SetStaticMesh(CylinderMesh.Object);
	}

	if (ShapeMaterial.Succeeded())
	{
		BaseMesh->SetMaterial(0, ShapeMaterial.Object);
		ButtonMesh->SetMaterial(0, ShapeMaterial.Object);
	}

	Trigger = CreateDefaultSubobject<UBoxComponent>(TEXT("Trigger"));
	Trigger->SetupAttachment(SceneRoot);
	Trigger->SetBoxExtent(FVector(30.0f, 30.0f, 30.0f));
	Trigger->SetRelativeLocation(FVector(0.0f, 0.0f, 30.0f));
	Trigger->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
}

void AGimmickSwitch::BeginPlay()
{
	Super::BeginPlay();

	ButtonDefaultLocation = ButtonMesh->GetRelativeLocation();

	ButtonMaterial = ButtonMesh->CreateAndSetMaterialInstanceDynamic(0);

	if (UMaterialInstanceDynamic* BaseMaterial = BaseMesh->CreateAndSetMaterialInstanceDynamic(0))
	{
		BaseMaterial->SetVectorParameterValue(TEXT("Color"), FLinearColor(0.05f, 0.05f, 0.05f));
	}

	Trigger->OnComponentBeginOverlap.AddDynamic(this, &AGimmickSwitch::OnTriggerBeginOverlap);

	UpdateVisual();
	NotifyTargets();
}

void AGimmickSwitch::Toggle()
{
	SetSwitchState(!bIsOn);
}

void AGimmickSwitch::SetSwitchState(bool bNewIsOn)
{
	if (bIsOn == bNewIsOn)
	{
		return;
	}

	bIsOn = bNewIsOn;
	UpdateVisual();
	NotifyTargets();
}

void AGimmickSwitch::OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{

	const APawn* Pawn = Cast<APawn>(OtherActor);
	if (Pawn == nullptr || !Pawn->IsPlayerControlled())
	{
		return;
	}

	Toggle();
}

void AGimmickSwitch::UpdateVisual()
{

	const FVector Offset = bIsOn ? FVector(0.0f, 0.0f, -PressDepth) : FVector::ZeroVector;
	ButtonMesh->SetRelativeLocation(ButtonDefaultLocation + Offset);

	if (ButtonMaterial)
	{
		ButtonMaterial->SetVectorParameterValue(TEXT("Color"), bIsOn ? OnColor : OffColor);
	}
}

void AGimmickSwitch::NotifyTargets()
{

	for (AActor* Target : Targets)
	{
		if (Target && Target->Implements<UGimmickInterface>())
		{
			IGimmickInterface::Execute_OnSwitchChanged(Target, bIsOn);
		}
	}
}