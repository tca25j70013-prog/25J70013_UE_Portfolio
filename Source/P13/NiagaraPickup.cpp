

#include "NiagaraPickup.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "NiagaraComponent.h"
#include "NiagaraFunctionLibrary.h"
#include "NiagaraSystem.h"
#include "GameFramework/Pawn.h"
#include "UObject/ConstructorHelpers.h"

ANiagaraPickup::ANiagaraPickup()
{
	PrimaryActorTick.bCanEverTick = true;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(60.0f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RootComponent = Collision;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetRelativeScale3D(FVector(0.5f));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	if (SphereMesh.Succeeded())
	{
		Mesh->SetStaticMesh(SphereMesh.Object);
	}

	AuraEffect = CreateDefaultSubobject<UNiagaraComponent>(TEXT("AuraEffect"));
	AuraEffect->SetupAttachment(RootComponent);
	AuraEffect->SetAutoActivate(false);
}

void ANiagaraPickup::BeginPlay()
{
	Super::BeginPlay();

	Collision->OnComponentBeginOverlap.AddDynamic(this, &ANiagaraPickup::OnOverlap);

	if (AuraSystem)
	{
		AuraEffect->SetAsset(AuraSystem);
		AuraEffect->Activate(true);
	}

	CurrentColor = ColorA;
}

void ANiagaraPickup::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bCollected)
	{
		return;
	}

	ElapsedTime += DeltaTime;
	const float Alpha = (FMath::Sin(ElapsedTime * ColorSpeed) + 1.0f) * 0.5f;
	CurrentColor = FMath::Lerp(ColorA, ColorB, Alpha);
	AuraEffect->SetVariableLinearColor(ColorParamName, CurrentColor);

	Mesh->AddLocalRotation(FRotator(0.0f, 90.0f * DeltaTime, 0.0f));
}

void ANiagaraPickup::OnOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex,
	bool bFromSweep, const FHitResult& SweepResult)
{
	if (bCollected)
	{
		return;
	}

	const APawn* Pawn = Cast<APawn>(OtherActor);
	if (Pawn == nullptr || !Pawn->IsPlayerControlled())
	{
		return;
	}

	bCollected = true;

	AuraEffect->Deactivate();

	if (PickupBurstSystem)
	{
		UNiagaraComponent* Burst = UNiagaraFunctionLibrary::SpawnSystemAtLocation(
			GetWorld(),
			PickupBurstSystem,
			GetActorLocation(),
			FRotator::ZeroRotator,
			FVector(1.0f),
			true, 
			false); 

		if (Burst)
		{
			Burst->SetVariableLinearColor(ColorParamName, CurrentColor);
			Burst->Activate(true);
		}
	}

	Mesh->SetVisibility(false);
	Collision->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SetLifeSpan(2.0f);
}