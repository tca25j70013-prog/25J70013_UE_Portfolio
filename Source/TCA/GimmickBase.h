
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GimmickInterface.h"
#include "GimmickBase.generated.h"

UENUM(BlueprintType)
enum class EGimmickCondition : uint8
{
	AllSwitchesOn UMETA(DisplayName = "All Switches On"),
	AnySwitchOn   UMETA(DisplayName = "Any Switch On") 
};

UCLASS(Abstract)
class AGimmickBase : public AActor, public IGimmickInterface
{
	GENERATED_BODY()

public:

	virtual void RegisterSwitch_Implementation(AGimmickSwitch* Switch) override;
	virtual void OnSwitchChanged_Implementation(AGimmickSwitch* Switch, bool bIsOn) override;

	UFUNCTION(BlueprintPure, Category = "Gimmick")
	bool IsActive() const { return bIsActive; }

protected:
	virtual void BeginPlay() override;

	virtual void OnActivationChanged(bool bNewActive, bool bInstant) {}

	UPROPERTY(EditAnywhere, Category = "Gimmick")
	EGimmickCondition Condition = EGimmickCondition::AllSwitchesOn;

private:
	bool EvaluateCondition() const;

	void UpdateActivation(bool bInstant);

	UPROPERTY(VisibleInstanceOnly, Category = "Gimmick")
	TArray<TObjectPtr<AGimmickSwitch>> RegisteredSwitches;

	bool bIsActive = false;
};