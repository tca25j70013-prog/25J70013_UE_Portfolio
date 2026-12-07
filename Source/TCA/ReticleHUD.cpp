
#include "ReticleHUD.h"
#include "Engine/Canvas.h"
#include "CanvasItem.h"

void AReticleHUD::DrawHUD()
{
	Super::DrawHUD();

	if (Canvas == nullptr)
	{
		return;
	}

	const FVector2D Center(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.5f);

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