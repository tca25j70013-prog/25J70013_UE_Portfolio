#include "TMapSortActor.h"

ATMapSortActor::ATMapSortActor()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATMapSortActor::BeginPlay()
{
	Super::BeginPlay();
	TMap<int32, FString> NameMap;
	NameMap.Add(7, TEXT("Tanaka"));
	NameMap.Add(1, TEXT("Sato"));
	NameMap.Add(15, TEXT("Takeda"));
	NameMap.Add(4, TEXT("Takahashi"));
	NameMap.Add(12, TEXT("Miura"));

	PrintMap(TEXT("Before KeySort"), NameMap);
	NameMap.KeySort(TLess<int32>());

	PrintMap(TEXT("After KeySort"), NameMap);
}

void ATMapSortActor::PrintMap(const TCHAR* Title, const TMap<int32, FString>& Map) const
{
	UE_LOG(LogTemp, Log, TEXT("===== %s ====="), Title);

	for (const TPair<int32, FString>& Pair : Map)
	{
		UE_LOG(LogTemp, Log, TEXT("[%d, %s]"), Pair.Key, *Pair.Value);
	}
}