#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InteractableInterface.h"
#include "GimmickSwitch.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UMaterialInstanceDynamic;
class APlayerController;

UENUM(BlueprintType)
enum class ESwitchType : uint8
{
	Toggle   UMETA(DisplayName = "Toggle"),
	Pressure UMETA(DisplayName = "Pressure"),
	Interact UMETA(DisplayName = "Interact")
};

UCLASS()
class AGimmickSwitch : public AActor, public IInteractableInterface
{
	GENERATED_BODY()

public:
	AGimmickSwitch();

	virtual bool CanInteract_Implementation(AActor* Interactor) const override;
	virtual void Interact_Implementation(AActor* Interactor) override;
	virtual FText GetInteractText_Implementation() const override;

	UFUNCTION(BlueprintCallable, Category = "Switch")
	void Toggle();

	UFUNCTION(BlueprintCallable, Category = "Switch")
	void SetSwitchState(bool bNewIsOn);

	UFUNCTION(BlueprintPure, Category = "Switch")
	bool IsOn() const { return bIsOn; }

protected:
	virtual void PostInitializeComponents() override;
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<UStaticMeshComponent> ButtonMesh;

	UPROPERTY(VisibleAnywhere, Category = "Switch")
	TObjectPtr<UBoxComponent> Trigger;

	UPROPERTY(EditInstanceOnly, Category = "Switch")
	TArray<TObjectPtr<AActor>> Targets;

	UPROPERTY(EditAnywhere, Category = "Switch")
	ESwitchType SwitchType = ESwitchType::Toggle;

	UPROPERTY(EditAnywhere, Category = "Switch")
	bool bIsOn = false;

	UPROPERTY(EditAnywhere, Category = "Switch")
	float PressDepth = 3.0f;

	UPROPERTY(EditAnywhere, Category = "Switch")
	FLinearColor OffColor = FLinearColor(1.0f, 0.1f, 0.1f);

	UPROPERTY(EditAnywhere, Category = "Switch")
	FLinearColor OnColor = FLinearColor(0.1f, 1.0f, 0.2f);

	UPROPERTY(EditAnywhere, Category = "Switch|Pressure", meta = (ClampMin = "0.02"))
	float PressureCheckInterval = 0.1f;

	UPROPERTY(EditAnywhere, Category = "Switch|Timer", meta = (ClampMin = "0.0"))
	float AutoOffTime = 0.0f;

	UPROPERTY(EditAnywhere, Category = "Switch|Timer", meta = (ClampMin = "0.05"))
	float BlinkInterval = 0.25f;

	UPROPERTY(EditAnywhere, Category = "Switch|Focus")
	bool bFocusOnGimmick = true;

	UPROPERTY(EditAnywhere, Category = "Switch|Focus")
	bool bFocusOnlyWhenTurnedOn = false;

	UPROPERTY(EditAnywhere, Category = "Switch|Focus", meta = (ClampMin = "0.05"))
	float CameraBlendTime = 0.6f;

	UPROPERTY(EditAnywhere, Category = "Switch|Focus", meta = (ClampMin = "0.05"))
	float HoldTime = 1.5f;

private:
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	void CheckPressure();
	bool IsPressed() const;

	void UpdateVisual();
	void NotifyTargets();
	void NotifyTarget(AActor* Target);

	void StartAutoOff();
	void StopAutoOff();
	void OnAutoOff();
	void OnBlink();

	void StartFocus();
	void FocusNextTarget();
	void OnCameraArrived();
	void OnHoldFinished();
	void EndFocus();
	void FinishFocus();

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> ButtonMaterial;

	FVector ButtonDefaultLocation;

	bool bIsFocusing = false;
	int32 FocusIndex = 0;
	FTimerHandle FocusTimer;
	FTimerHandle PressureTimer;
	FTimerHandle AutoOffTimer;
	FTimerHandle BlinkTimer;
	bool bBlinkState = false;
	TWeakObjectPtr<APlayerController> FocusController;
};