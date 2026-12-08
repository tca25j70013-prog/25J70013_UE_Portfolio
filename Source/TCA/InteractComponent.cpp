#include "InteractComponent.h"
#include "InteractableInterface.h"
#include "GrabComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Engine/LocalPlayer.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "DrawDebugHelpers.h"

UInteractComponent::UInteractComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UInteractComponent::BeginPlay()
{
	Super::BeginPlay();
	TryBindInput();
}

void UInteractComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (APlayerController* PC = GetPlayerController())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (InteractMappingContext)
			{
				Subsystem->RemoveMappingContext(InteractMappingContext);
			}
		}
	}

	Super::EndPlay(EndPlayReason);
}

APlayerController* UInteractComponent::GetPlayerController() const
{
	const APawn* Pawn = Cast<APawn>(GetOwner());
	return Pawn ? Cast<APlayerController>(Pawn->GetController()) : nullptr;
}

void UInteractComponent::TryBindInput()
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
		if (InteractMappingContext)
		{
			Subsystem->AddMappingContext(InteractMappingContext, MappingPriority);
		}
	}

	if (UEnhancedInputComponent* Input = Cast<UEnhancedInputComponent>(PC->InputComponent))
	{
		if (InteractAction)
		{
			Input->BindAction(InteractAction, ETriggerEvent::Started, this, &UInteractComponent::Interact);
		}
	}

	bInputBound = true;
}

void UInteractComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	TryBindInput();
	FocusedActor = FindInteractable();
}

AActor* UInteractComponent::FindInteractable() const
{
	APlayerController* PC = GetPlayerController();
	if (PC == nullptr || PC->GetViewTarget() != GetOwner())
	{
		return nullptr;
	}

	if (const UGrabComponent* Grab = GetOwner()->FindComponentByClass<UGrabComponent>())
	{
		if (Grab->IsHolding())
		{
			return nullptr;
		}
	}

	FVector ViewLocation;
	FRotator ViewRotation;
	PC->GetPlayerViewPoint(ViewLocation, ViewRotation);

	const FVector Start = ViewLocation;
	const FVector End = Start + ViewRotation.Vector() * InteractDistance;

	FCollisionQueryParams Params(SCENE_QUERY_STAT(InteractTrace), false, GetOwner());
	FHitResult Hit;
	const bool bHit = GetWorld()->LineTraceSingleByChannel(Hit, Start, End, ECC_Visibility, Params);

	if (bDrawDebugTrace)
	{
		DrawDebugLine(GetWorld(), Start, bHit ? Hit.ImpactPoint : End, bHit ? FColor::Green : FColor::Red, false, 0.0f);
	}

	AActor* HitActor = Hit.GetActor();
	if (!bHit || HitActor == nullptr || !HitActor->Implements<UInteractableInterface>())
	{
		return nullptr;
	}

	if (!IInteractableInterface::Execute_CanInteract(HitActor, GetOwner()))
	{
		return nullptr;
	}

	return HitActor;
}

void UInteractComponent::Interact()
{
	AActor* Target = FocusedActor.Get();
	if (Target == nullptr || !Target->Implements<UInteractableInterface>())
	{
		return;
	}

	if (!IInteractableInterface::Execute_CanInteract(Target, GetOwner()))
	{
		return;
	}

	IInteractableInterface::Execute_Interact(Target, GetOwner());
}

FText UInteractComponent::GetFocusedText() const
{
	const AActor* Target = FocusedActor.Get();
	if (Target == nullptr || !Target->Implements<UInteractableInterface>())
	{
		return FText::GetEmpty();
	}

	return IInteractableInterface::Execute_GetInteractText(Target);
}