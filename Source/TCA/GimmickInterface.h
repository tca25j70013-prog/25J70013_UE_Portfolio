
#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GimmickInterface.generated.h"

UINTERFACE(MinimalAPI, Blueprintable)
class UGimmickInterface : public UInterface
{
	GENERATED_BODY()
};

class IGimmickInterface
{
	GENERATED_BODY()

public:
	// スイッチのON/OFFが切り替わったときに呼ばれる
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Gimmick")
	void OnSwitchChanged(bool bIsOn);
};