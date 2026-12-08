#include "ReticleHUD.h"
#include "InteractComponent.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Font.h"
#include "CanvasItem.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"

void AReticleHUD::DrawHUD()
{
	Super::DrawHUD();

	if (Canvas == nullptr)
	{
		return;
	}

	const FVector2D Center(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.5f);

	DrawReticle(Center);
	DrawInteractPrompt(Center);
}

void AReticleHUD::DrawReticle(const FVector2D& Center)
{
	FCanvasNGonItem Dot(Center, FVector2D(DotRadius, DotRadius), 16, ReticleColor);
	Dot.BlendMode = SE_BLEND_Translucent;
	Canvas->DrawItem(Dot);

	if (bDrawCross)
	{
		const float HalfT = CrossThickness * 0.5f;

		DrawRect(ReticleColor, Center.X - HalfT, Center.Y - CrossGap - CrossLength, CrossThickness, CrossLength);
		DrawRect(ReticleColor, Center.X - HalfT, Center.Y + CrossGap, CrossThickness, CrossLength);
		DrawRect(ReticleColor, Center.X - CrossGap - CrossLength, Center.Y - HalfT, CrossLength, CrossThickness);
		DrawRect(ReticleColor, Center.X + CrossGap, Center.Y - HalfT, CrossLength, CrossThickness);
	}
}

void AReticleHUD::DrawInteractPrompt(const FVector2D& Center)
{
	APawn* Pawn = PlayerOwner ? PlayerOwner->GetPawn() : nullptr;
	if (Pawn == nullptr || PlayerOwner->GetViewTarget() != Pawn)
	{
		return;
	}

	const UInteractComponent* Interact = Pawn->FindComponentByClass<UInteractComponent>();
	if (Interact == nullptr || Interact->GetFocusedActor() == nullptr)
	{
		return;
	}

	UFont* Font = GEngine->GetMediumFont();
	const FString Label = Interact->GetFocusedText().ToString();

	float KeyTextW = 0.0f;
	float KeyTextH = 0.0f;
	float LabelW = 0.0f;
	float LabelH = 0.0f;
	GetTextSize(InteractKeyLabel, KeyTextW, KeyTextH, Font, PromptTextScale);
	GetTextSize(Label, LabelW, LabelH, Font, PromptTextScale);

	const float Padding = 10.0f;
	const float Border = 2.0f;
	const float KeySize = FMath::Max(KeyTextW, KeyTextH) + Padding;
	const float BoxH = KeySize + Padding * 2.0f;
	const float BoxW = Padding + KeySize + Padding * 1.5f + LabelW + Padding * 2.0f;

	const float BoxX = Center.X + PromptOffset.X;
	const float BoxY = Center.Y + PromptOffset.Y - BoxH * 0.5f;

	DrawRect(PromptBackgroundColor, BoxX, BoxY, BoxW, BoxH);

	const float KeyX = BoxX + Padding;
	const float KeyY = BoxY + Padding;
	DrawRect(KeyBorderColor, KeyX, KeyY, KeySize, KeySize);
	DrawRect(KeyBackgroundColor, KeyX + Border, KeyY + Border, KeySize - Border * 2.0f, KeySize - Border * 2.0f);

	DrawText(InteractKeyLabel, PromptTextColor,
		KeyX + (KeySize - KeyTextW) * 0.5f, KeyY + (KeySize - KeyTextH) * 0.5f,
		Font, PromptTextScale);

	DrawText(Label, PromptTextColor,
		KeyX + KeySize + Padding * 1.5f, BoxY + (BoxH - LabelH) * 0.5f,
		Font, PromptTextScale);
}