#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RespawnVolume.generated.h"

class UBoxComponent;
class UArrowComponent;

UCLASS()
class ARespawnVolume : public AActor
{
	GENERATED_BODY()

public:
	ARespawnVolume();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, Category = "Respawn")
	TObjectPtr<UBoxComponent> Volume;

	UPROPERTY(VisibleAnywhere, Category = "Respawn")
	TObjectPtr<UArrowComponent> PlayerRespawnPoint;

	UPROPERTY(VisibleAnywhere, Category = "Respawn")
	TObjectPtr<UArrowComponent> ObjectRespawnPoint;

	UPROPERTY(EditAnywhere, Category = "Respawn")
	bool bRespawnPhysicsObjects = true;

	UPROPERTY(EditAnywhere, Category = "Respawn", meta = (ClampMin = "0.02"))
	float CheckInterval = 0.1f;

private:
	void CheckVolume();

	FTimerHandle CheckTimer;
};