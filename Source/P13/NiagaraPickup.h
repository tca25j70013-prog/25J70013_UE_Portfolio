
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "NiagaraPickup.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UNiagaraComponent;
class UNiagaraSystem;

UCLASS()
class ANiagaraPickup : public AActor
{
	GENERATED_BODY()

public:
	ANiagaraPickup();
	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, Category = "Pickup")
	TObjectPtr<UStaticMeshComponent> Mesh;

	UPROPERTY(VisibleAnywhere, Category = "Effect")
	TObjectPtr<UNiagaraComponent> AuraEffect;

	UPROPERTY(EditAnywhere, Category = "Effect")
	TObjectPtr<UNiagaraSystem> AuraSystem;

	UPROPERTY(EditAnywhere, Category = "Effect")
	TObjectPtr<UNiagaraSystem> PickupBurstSystem;

	UPROPERTY(EditAnywhere, Category = "Effect")
	FLinearColor ColorA = FLinearColor(0.0f, 0.6f, 1.0f);

	UPROPERTY(EditAnywhere, Category = "Effect")
	FLinearColor ColorB = FLinearColor(1.0f, 0.2f, 0.8f);

	UPROPERTY(EditAnywhere, Category = "Effect")
	float ColorSpeed = 2.0f;

	UPROPERTY(EditAnywhere, Category = "Effect")
	FName ColorParamName = TEXT("Color");

private:
	UFUNCTION()
	void OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
		bool bFromSweep, const FHitResult& SweepResult);

	float ElapsedTime = 0.0f;
	FLinearColor CurrentColor;
	bool bCollected = false;
};