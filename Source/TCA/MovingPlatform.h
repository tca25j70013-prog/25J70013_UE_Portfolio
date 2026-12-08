#pragma once

#include "CoreMinimal.h"
#include "GimmickBase.h"
#include "MovingPlatform.generated.h"

class UStaticMeshComponent;
class UCameraComponent;

UCLASS()
class AMovingPlatform : public AGimmickBase
{
	GENERATED_BODY()

public:
	AMovingPlatform();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void OnActivationChanged(bool bNewActive, bool bInstant) override;

	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<USceneComponent> SceneRoot;

	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<UStaticMeshComponent> PlatformMesh;

	UPROPERTY(VisibleAnywhere, Category = "Platform")
	TObjectPtr<UCameraComponent> FocusCamera;

	UPROPERTY(EditAnywhere, Category = "Platform", meta = (MakeEditWidget = true))
	FVector EndOffset = FVector(600.0f, 0.0f, 0.0f);

	UPROPERTY(EditAnywhere, Category = "Platform", meta = (ClampMin = "0.05"))
	float MoveTime = 3.0f;

	UPROPERTY(EditAnywhere, Category = "Platform")
	bool bLoopWhileActive = false;

	UPROPERTY(EditAnywhere, Category = "Platform", meta = (ClampMin = "0.0"))
	float WaitTime = 1.0f;

private:
	void ApplyPosition();

	FVector StartLocation;
	float CurrentAlpha = 0.0f;
	float TargetAlpha = 0.0f;
	float WaitRemaining = 0.0f;
	bool bActive = false;
};