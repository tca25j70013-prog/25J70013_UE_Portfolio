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

	UPROPERTY(EditAnywhere, Category = "Interact Prompt")
	FString InteractKeyLabel = TEXT("E");

	UPROPERTY(EditAnywhere, Category = "Interact Prompt")
	FVector2D PromptOffset = FVector2D(40.0f, -20.0f);

	UPROPERTY(EditAnywhere, Category = "Interact Prompt")
	float PromptTextScale = 1.2f;

	UPROPERTY(EditAnywhere, Category = "Interact Prompt")
	FLinearColor PromptBackgroundColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.6f);

	UPROPERTY(EditAnywhere, Category = "Interact Prompt")
	FLinearColor KeyBorderColor = FLinearColor(0.9f, 0.9f, 0.9f, 0.9f);

	UPROPERTY(EditAnywhere, Category = "Interact Prompt")
	FLinearColor KeyBackgroundColor = FLinearColor(0.05f, 0.05f, 0.05f, 0.9f);

	UPROPERTY(EditAnywhere, Category = "Interact Prompt")
	FLinearColor PromptTextColor = FLinearColor::White;

private:
	void DrawReticle(const FVector2D& Center);
	void DrawInteractPrompt(const FVector2D& Center);
};