
#include "GrabComponent.h"
#include "PhysicsEngine/PhysicsHandleComponent.h"
#include "Components/PrimitiveComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "DrawDebugHelpers.h"

UGrabComponent::UGrabComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UGrabComponent::BeginPlay()
{
	Super::BeginPlay();

	PhysicsHandle = GetOwner()->FindComponentByClass<UPhysicsHandleComponent>();
	if (PhysicsHandle == nullptr)
	{
		PhysicsHandle = NewObject<UPhysicsHandleComponent>(GetOwner(), TEXT("GrabPhysicsHandle"));
		PhysicsHandle->RegisterComponent();
	}

	TryBindInput();
}

void UGrabComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Release();

	if (APlayerController* PC = GetPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (GrabMappingContext)
			{
				Subsystem->RemoveMappingContext(GrabMappingContext);
			}
		}
	}

	Super::EndPlay(EndPlayReason);
}

APlayerController* UGrabComponent::GetPlayerController() const
{
	const APawn* Pawn = Cast<APawn>(GetOwner());
	return Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
}

bool UGrabComponent::GetViewPoint(FVector& OutLocation, FRotator& OutRotation) const
{
	APlayerController* PC = GetPlayerController();
	if (PC == nullptr)
	{
		return false;
	}

	if (PC->GetViewTarget() != GetOwner())
	{
		return false;
	}

	PC->GetPlayerViewPoint(OutLocation, OutRotation);
	return true;
}

void UGrabComponent::TryBindInput()
{
	if (bInputBound)
	{
		return;
	}

	APlayerController* PC = GetPlayerController();
	if (PC == nullptr || PC->InputComponent == nullptr)
	{
		return; 
	}

	if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
		ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
	{
		if (GrabMappingContext)
		{
			Subsystem->AddMappingContext(GrabMappingContext, MappingPriority);
		}
	}

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PC->InputComponent))
	{
		if (GrabAction)
		{
			Input->BindAction(GrabAction, ETriggerEvent::Started, this, &UGrabComponent::ToggleGrab);
		}
	}

	bInputBound = true;
}

void UGrabComponent::ToggleGrab()
{
	if (IsHolding())
	{
		Release();
	}
	else
	{
		TryGrab();
	}
}

bool UGrabComponent::TryGrab()
{
	FVector ViewLocation;
	FRotator ViewRotation;
	if (!GetViewPoint(ViewLocation, ViewRotation))
	{
		return false;
	}

	const FVector Start = ViewLocation;
	const FVector End = Start + ViewRotation.Vector() * MaxGrabDistance;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(GrabTrace), false, GetOwner());
	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	if (bDrawDebugTrace)
	{
		DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End, bHit ? FColor::Green : FColor::Red, false, 1.0f);
	}

	UPrimitiveComponent* Component = Hit.GetComponent();
	if (!bHit || Component == nullptr || !Component->IsSimulatingPhysics())
	{
		return false;
	}

	HeldComponent = Component;

	HoldDistance = FMath::Clamp(FVector::Dist(ViewLocation, Component->GetComponentLocation()), MinHoldDistance, MaxHoldDistance);

	RelativeRotation = ViewRotation.Quaternion().Inverse() * Component->GetComponentQuat();

	SavedPawnResponse = Component->GetCollisionResponseToChannel(ECC_Pawn);
	Component->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

	Component->WakeAllRigidBodies();
	PhysicsHandle->GrabComponentAtLocationWithRotation(
		Component, NAME_None, Component->GetComponentLocation(), Component->GetComponentRotation());

	return true;
}

void UGrabComponent::Release()
{
	if (HeldComponent == nullptr)
	{
		return;
	}

	HeldComponent->SetCollisionResponseToChannel(ECC_Pawn, SavedPawnResponse);

	if (PhysicsHandle)
	{
		PhysicsHandle->ReleaseComponent();
	}

	HeldComponent = nullptr;
}

void UGrabComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TryBindInput();

	if (!IsHolding())
	{
		return;
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	if (!GetViewPoint(ViewLocation, ViewRotation))
	{
		return;
	}

	const FVector TargetLocation = ViewLocation + ViewRotation.Vector() * HoldDistance;
	const FRotator TargetRotation = (ViewRotation.Quaternion() * RelativeRotation).Rotator();
	PhysicsHandle->SetTargetLocationAndRotation(TargetLocation, TargetRotation);

	if (FVector::Dist(HeldComponent->GetComponentLocation(), TargetLocation) > BreakDistance)
	{
		Release();
	}
}