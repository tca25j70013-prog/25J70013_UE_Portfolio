#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "InteractComponent.generated.h"

class UInputAction;
class UInputMappingContext;
class APlayerController;

UCLASS(ClassGroup = (Custom), meta = (BlueprintSpawnableComponent))
class UInteractComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UInteractComponent();

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Interact")
	void Interact();

	UFUNCTION(BlueprintPure, Category = "Interact")
	AActor* GetFocusedActor() const { return FocusedActor.Get(); }

	UFUNCTION(BlueprintPure, Category = "Interact")
	FText GetFocusedText() const;

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UPROPERTY(EditAnywhere, Category = "Interact|Input")
	TObjectPtr<UInputAction> InteractAction;

	UPROPERTY(EditAnywhere, Category = "Interact|Input")
	TObjectPtr<UInputMappingContext> InteractMappingContext;

	UPROPERTY(EditAnywhere, Category = "Interact|Input")
	int32 MappingPriority = 1;

	UPROPERTY(EditAnywhere, Category = "Interact")
	float InteractDistance = 250.0f;

	UPROPERTY(EditAnywhere, Category = "Interact")
	bool bDrawDebugTrace = false;

private:
	APlayerController* GetPlayerController() const;
	void TryBindInput();
	AActor* FindInteractable() const;

	TWeakObjectPtr<AActor> FocusedActor;
	bool bInputBound = false;
};