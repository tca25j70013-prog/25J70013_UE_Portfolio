
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "ReticleHUD.generated.h"

UCLASS()
class AReticleHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

protected:
	UPROPERTY(EditAnywhere, Category = "Reticle")
	FLinearColor ReticleColor = FLinearColor(0.9f, 0.9f, 0.9f, 0.9f);

	UPROPERTY(EditAnywhere, Category = "Reticle")
	float DotRadius = 4.0f;

	UPROPERTY(EditAnywhere, Category = "Reticle")
	bool bDrawCross = false;

	UPROPERTY(EditAnywhere, Category = "Reticle", meta = (EditCondition = "bDrawCross"))
	float CrossLength = 10.0f;

	UPROPERTY(EditAnywhere, Category = "Reticle", meta = (EditCondition = "bDrawCross"))
	float CrossThickness = 2.0f;

	UPROPERTY(EditAnywhere, Category = "Reticle", meta = (EditCondition = "bDrawCross"))
	float CrossGap = 6.0f;
};