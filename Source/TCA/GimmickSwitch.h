
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GimmickSwitch.generated.h"

class UStaticMeshComponent;
class UBoxComponent;
class UMaterialInstanceDynamic;

UCLASS()
class AGimmickSwitch : public AActor
{
	GENERATED_BODY()

public:
	AGimmickSwitch();

	UFUNCTION(BlueprintCallable, Category = "Switch")
	void Toggle();

	UFUNCTION(BlueprintCallable, Category = "Switch")
	void SetSwitchState(bool bNewIsOn);

protected:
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
	bool bIsOn = false;

	UPROPERTY(EditAnywhere, Category = "Switch")
	float PressDepth = 3.0f;

	UPROPERTY(EditAnywhere, Category = "Switch")
	FLinearColor OffColor = FLinearColor(1.0f, 0.1f, 0.1f);

	UPROPERTY(EditAnywhere, Category = "Switch")
	FLinearColor OnColor = FLinearColor(0.1f, 1.0f, 0.2f);

private:
	UFUNCTION()
	void OnTriggerBeginOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	void UpdateVisual();

	void NotifyTargets();

	UPROPERTY()
	TObjectPtr<UMaterialInstanceDynamic> ButtonMaterial;

	FVector ButtonDefaultLocation;
};