#include "GimmickSwitch.h"
#include "GimmickInterface.h"
#include "Components/StaticMeshComponent.h"
#include "Components/BoxComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "TimerManager.h"
#include "Engine/OverlapResult.h"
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

void AGimmickSwitch::PostInitializeComponents()
{
	Super::PostInitializeComponents();

	for (AActor* Target : Targets)
	{
		if (Target && Target->Implements<UGimmickInterface>())
		{
			IGimmickInterface::Execute_RegisterSwitch(Target, this);
		}
	}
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

	if (SwitchType == ESwitchType::Pressure)
	{
		GetWorldTimerManager().SetTimer(PressureTimer, this, &AGimmickSwitch::CheckPressure, PressureCheckInterval, true);
	}
	else if (SwitchType == ESwitchType::Toggle)
	{
		Trigger->OnComponentBeginOverlap.AddDynamic(this, &AGimmickSwitch::OnTriggerBeginOverlap);
	}

	UpdateVisual();
}

void AGimmickSwitch::Toggle()
{
	SetSwitchState(!bIsOn);
}

bool AGimmickSwitch::CanInteract_Implementation(AActor* Interactor) const
{
	return SwitchType == ESwitchType::Interact && !bIsFocusing;
}

void AGimmickSwitch::Interact_Implementation(AActor* Interactor)
{
	Toggle();
}

FText AGimmickSwitch::GetInteractText_Implementation() const
{
	return bIsOn
		? NSLOCTEXT("GimmickSwitch", "TurnOff", "TURN OFF")
		: NSLOCTEXT("GimmickSwitch", "TurnOn", "TURN ON");
}

void AGimmickSwitch::SetSwitchState(bool bNewIsOn)
{
	if (bIsOn == bNewIsOn || bIsFocusing)
	{
		return;
	}

	bIsOn = bNewIsOn;
	StopAutoOff();
	UpdateVisual();

	const bool bShouldFocus = bFocusOnGimmick && Targets.Num() > 0 && (bIsOn || !bFocusOnlyWhenTurnedOn);

	if (bShouldFocus)
	{
		StartFocus();
	}
	else
	{
		NotifyTargets();

		if (bIsOn)
		{
			StartAutoOff();
		}
	}
}

void AGimmickSwitch::StartAutoOff()
{
	if (AutoOffTime <= 0.0f)
	{
		return;
	}

	GetWorldTimerManager().SetTimer(AutoOffTimer, this, &AGimmickSwitch::OnAutoOff, AutoOffTime, false);
	GetWorldTimerManager().SetTimer(BlinkTimer, this, &AGimmickSwitch::OnBlink, BlinkInterval, true);
}

void AGimmickSwitch::StopAutoOff()
{
	GetWorldTimerManager().ClearTimer(AutoOffTimer);
	GetWorldTimerManager().ClearTimer(BlinkTimer);
	bBlinkState = false;
}

void AGimmickSwitch::OnAutoOff()
{
	StopAutoOff();
	SetSwitchState(false);
}

void AGimmickSwitch::OnBlink()
{
	bBlinkState = !bBlinkState;

	if (ButtonMaterial)
	{
		ButtonMaterial->SetVectorParameterValue(TEXT("Color"), bBlinkState ? FLinearColor::White : OnColor);
	}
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

void AGimmickSwitch::CheckPressure()
{
	if (bIsFocusing)
	{
		return;
	}

	SetSwitchState(IsPressed());
}

bool AGimmickSwitch::IsPressed() const
{
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(PressureSwitch), false, this);

	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByObjectType(
		Overlaps,
		Trigger->GetComponentLocation(),
		Trigger->GetComponentQuat(),
		ObjectParams,
		FCollisionShape::MakeBox(Trigger->GetScaledBoxExtent()),
		QueryParams);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		const UPrimitiveComponent* Component = Overlap.GetComponent();
		if (Component && Component->IsSimulatingPhysics())
		{
			return true;
		}

		const APawn* Pawn = Cast<APawn>(Overlap.GetActor());
		if (Pawn && Pawn->IsPlayerControlled())
		{
			return true;
		}
	}

	return false;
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
		NotifyTarget(Target);
	}
}

void AGimmickSwitch::NotifyTarget(AActor* Target)
{
	if (Target && Target->Implements<UGimmickInterface>())
	{
		IGimmickInterface::Execute_OnSwitchChanged(Target, this, bIsOn);
	}
}

void AGimmickSwitch::StartFocus()
{
	APlayerController* PC = GetWorld()->GetFirstPlayerController();
	if (PC == nullptr)
	{
		NotifyTargets();
		return;
	}

	bIsFocusing = true;
	FocusController = PC;
	FocusIndex = 0;

	PC->SetIgnoreMoveInput(true);
	PC->SetIgnoreLookInput(true);

	FocusNextTarget();
}

void AGimmickSwitch::FocusNextTarget()
{
	APlayerController* PC = FocusController.Get();
	if (PC == nullptr)
	{
		FinishFocus();
		return;
	}

	while (Targets.IsValidIndex(FocusIndex) &&
		(Targets[FocusIndex] == nullptr || !Targets[FocusIndex]->Implements<UGimmickInterface>()))
	{
		++FocusIndex;
	}

	if (!Targets.IsValidIndex(FocusIndex))
	{
		EndFocus();
		return;
	}

	PC->SetViewTargetWithBlend(Targets[FocusIndex], CameraBlendTime, VTBlend_Cubic);

	GetWorldTimerManager().SetTimer(FocusTimer, this, &AGimmickSwitch::OnCameraArrived, CameraBlendTime, false);
}

void AGimmickSwitch::OnCameraArrived()
{
	NotifyTarget(Targets[FocusIndex]);

	GetWorldTimerManager().SetTimer(FocusTimer, this, &AGimmickSwitch::OnHoldFinished, HoldTime, false);
}

void AGimmickSwitch::OnHoldFinished()
{
	++FocusIndex;
	FocusNextTarget();
}

void AGimmickSwitch::EndFocus()
{
	APlayerController* PC = FocusController.Get();
	if (PC == nullptr)
	{
		FinishFocus();
		return;
	}

	PC->SetViewTargetWithBlend(PC->GetPawn(), CameraBlendTime, VTBlend_Cubic);

	GetWorldTimerManager().SetTimer(FocusTimer, this, &AGimmickSwitch::FinishFocus, CameraBlendTime, false);
}

void AGimmickSwitch::FinishFocus()
{
	if (APlayerController* PC = FocusController.Get())
	{
		PC->SetIgnoreMoveInput(false);
		PC->SetIgnoreLookInput(false);
	}

	FocusController.Reset();
	bIsFocusing = false;

	if (bIsOn)
	{
		StartAutoOff();
	}
}