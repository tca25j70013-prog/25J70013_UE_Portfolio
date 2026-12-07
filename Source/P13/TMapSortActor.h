

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TMapSortActor.generated.h"

UCLASS()
class ATMapSortActor : public AActor
{
	GENERATED_BODY()

public:
	ATMapSortActor();

protected:
	virtual void BeginPlay() override;

private:
	void PrintMap(const TCHAR* Title, const TMap<int32, FString>& Map) const;
};