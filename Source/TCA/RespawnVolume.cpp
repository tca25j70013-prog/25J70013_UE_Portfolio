#include "RespawnVolume.h"
#include "Components/BoxComponent.h"
#include "Components/ArrowComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PawnMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Engine/OverlapResult.h"
#include "TimerManager.h"

ARespawnVolume::ARespawnVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	Volume = CreateDefaultSubobject<UBoxComponent>(TEXT("Volume"));
	Volume->SetBoxExtent(FVector(500.0f, 500.0f, 100.0f));
	Volume->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Volume->ShapeColor = FColor::Red;
	RootComponent = Volume;

	PlayerRespawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("PlayerRespawnPoint"));
	PlayerRespawnPoint->SetupAttachment(Volume);
	PlayerRespawnPoint->SetRelativeLocation(FVector(-700.0f, 0.0f, 300.0f));
	PlayerRespawnPoint->ArrowColor = FColor::Green;
	PlayerRespawnPoint->ArrowSize = 2.0f;

	ObjectRespawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("ObjectRespawnPoint"));
	ObjectRespawnPoint->SetupAttachment(Volume);
	ObjectRespawnPoint->SetRelativeLocation(FVector(-700.0f, 200.0f, 300.0f));
	ObjectRespawnPoint->ArrowColor = FColor::Cyan;
	ObjectRespawnPoint->ArrowSize = 1.0f;
}

void ARespawnVolume::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(CheckTimer, this, &ARespawnVolume::CheckVolume, CheckInterval, true);
}

void ARespawnVolume::CheckVolume()
{
	FCollisionObjectQueryParams ObjectParams;
	ObjectParams.AddObjectTypesToQuery(ECC_Pawn);
	ObjectParams.AddObjectTypesToQuery(ECC_PhysicsBody);
	ObjectParams.AddObjectTypesToQuery(ECC_WorldDynamic);

	FCollisionQueryParams QueryParams(SCENE_QUERY_STAT(RespawnVolume), false, this);

	TArray<FOverlapResult> Overlaps;
	GetWorld()->OverlapMultiByObjectType(
		Overlaps,
		Volume->GetComponentLocation(),
		Volume->GetComponentQuat(),
		ObjectParams,
		FCollisionShape::MakeBox(Volume->GetScaledBoxExtent()),
		QueryParams);

	for (const FOverlapResult& Overlap : Overlaps)
	{
		APawn* Pawn = Cast<APawn>(Overlap.GetActor());
		if (Pawn && Pawn->IsPlayerControlled())
		{
			const FRotator SpawnRotation = PlayerRespawnPoint->GetComponentRotation();
			Pawn->TeleportTo(PlayerRespawnPoint->GetComponentLocation(), SpawnRotation);

			if (UPawnMovementComponent* Movement = Pawn->GetMovementComponent())
			{
				Movement->StopMovementImmediately();
			}

			if (AController* Controller = Pawn->GetController())
			{
				Controller->SetControlRotation(SpawnRotation);
			}
			continue;
		}

		UPrimitiveComponent* Component = Overlap.GetComponent();
		if (bRespawnPhysicsObjects && Component && Component->IsSimulatingPhysics())
		{
			Component->SetWorldLocationAndRotation(
				ObjectRespawnPoint->GetComponentLocation(),
				FRotator::ZeroRotator,
				false,
				nullptr,
				ETeleportType::TeleportPhysics);
			Component->SetPhysicsLinearVelocity(FVector::ZeroVector);
			Component->SetPhysicsAngularVelocityInDegrees(FVector::ZeroVector);
		}
	}
}