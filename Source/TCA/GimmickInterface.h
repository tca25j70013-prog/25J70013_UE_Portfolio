
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GimmickInterface.generated.h"

class AGimmickSwitch;

UINTERFACE(MinimalAPI, Blueprintable)
class UGimmickInterface : public UInterface
{
	GENERATED_BODY()
};

class IGimmickInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Gimmick")
	void RegisterSwitch(AGimmickSwitch* Switch);

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Gimmick")
	void OnSwitchChanged(AGimmickSwitch* Switch, bool bIsOn);
};