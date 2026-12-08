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

	UFUNCTION(BlueprintCallable, Category = "HUD")
	void ShowGameClear();

	UFUNCTION(BlueprintPure, Category = "HUD")
	float GetElapsedTime() const;

protected:
	virtual void BeginPlay() override;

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

	UPROPERTY(EditAnywhere, Category = "Timer")
	bool bShowTimer = true;

	UPROPERTY(EditAnywhere, Category = "Timer")
	FVector2D TimerPosition = FVector2D(40.0f, 30.0f);

	UPROPERTY(EditAnywhere, Category = "Timer")
	float TimerTextScale = 1.5f;

	UPROPERTY(EditAnywhere, Category = "Clear")
	FString ClearMessage = TEXT("STAGE CLEAR");

	UPROPERTY(EditAnywhere, Category = "Clear")
	FLinearColor ClearOverlayColor = FLinearColor(0.0f, 0.0f, 0.0f, 0.55f);

	UPROPERTY(EditAnywhere, Category = "Clear")
	FLinearColor ClearTextColor = FLinearColor(1.0f, 0.85f, 0.2f);

private:
	void DrawReticle(const FVector2D& Center);
	void DrawInteractPrompt(const FVector2D& Center);
	void DrawTimer();
	void DrawClear(const FVector2D& Center);
	void DrawShadowedText(const FString& Text, const FLinearColor& Color, float X, float Y, UFont* Font, float Scale);
	FString FormatTime(float Seconds) const;

	float StartTime = 0.0f;
	float ClearTime = -1.0f;
};