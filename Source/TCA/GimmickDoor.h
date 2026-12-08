
#pragma once

#include "CoreMinimal.h"
#include "GimmickBase.h"
#include "GimmickDoor.generated.h"

class UStaticMeshComponent;
class UCameraComponent;

UCLASS()
class AGimmickDoor : public AGimmickBase
{
	GENERATED_BODY()

public:
	AGimmickDoor();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	virtual void OnActivationChanged(bool bNewActive, bool bInstant) override;

	UPROPERTY(VisibleAnywhere, Category = "Door")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, Category = "Door")
	TObjectPtr<UStaticMeshComponent> DoorMesh;

	UPROPERTY(VisibleAnywhere, Category = "Door")
	TObjectPtr<UCameraComponent> FocusCamera;

	UPROPERTY(EditAnywhere, Category = "Door")
	FVector OpenOffset = FVector(0.0f, 0.0f, 290.0f);

	UPROPERTY(EditAnywhere, Category = "Door", meta = (ClampMin = "0.05"))
	float MoveTime = 1.0f;

private:

	void ApplyDoorPosition();

	FVector ClosedLocation;

	float CurrentAlpha = 0.0f;
	float TargetAlpha = 0.0f;
};