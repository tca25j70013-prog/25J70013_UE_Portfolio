
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "GrabComponent.generated.h"

class UPhysicsHandleComponent;
class UPrimitiveComponent;
class UInputAction;
class UInputMappingContext;
class APlayerController;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UGrabComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UGrabComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Grab")
	void ToggleGrab();

	UFUNCTION(BlueprintCallable, Category = "Grab")
	bool TryGrab();

	UFUNCTION(BlueprintCallable, Category = "Grab")
	void Release();

	UFUNCTION(BlueprintPure, Category = "Grab")
	bool IsHolding() const { return HeldComponent != nullptr; }

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, Category = "Grab|Input")
	TObjectPtr<UInputAction> GrabAction;

	UPROPERTY(EditAnywhere, Category = "Grab|Input")
	TObjectPtr<UInputMappingContext> GrabMappingContext;

	UPROPERTY(EditAnywhere, Category = "Grab|Input")
	int32 MappingPriority = 1;

	UPROPERTY(EditAnywhere, Category = "Grab")
	float MaxGrabDistance = 400.0f;

	UPROPERTY(EditAnywhere, Category = "Grab")
	float MinHoldDistance = 150.0f;

	UPROPERTY(EditAnywhere, Category = "Grab")
	float MaxHoldDistance = 300.0f;

	UPROPERTY(EditAnywhere, Category = "Grab")
	float BreakDistance = 250.0f;

	UPROPERTY(EditAnywhere, Category = "Grab")
	bool bDrawDebugTrace = false;

private:
	APlayerController* GetPlayerController() const;

	bool GetViewPoint(FVector& OutLocation, FRotator& OutRotation) const;

	void TryBindInput();

	UPROPERTY()
	TObjectPtr<UPhysicsHandleComponent> PhysicsHandle;

	UPROPERTY()
	TObjectPtr<UPrimitiveComponent> HeldComponent;

	float HoldDistance = 0.0f;

	FQuat RelativeRotation = FQuat::Identity;

	TEnumAsByte<ECollisionResponse> SavedPawnResponse = ECR_Block;

	bool bInputBound = false;
};