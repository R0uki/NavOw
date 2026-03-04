#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "NavOWGameInstance.generated.h"

UCLASS()
class NAVOW_API UNavOWGameInstance : public UGameInstance
{
	GENERATED_BODY()

public:
	// Cette variable stockera la seed générée par le menu
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "PCG System")
	int32 WorldSeed = -1;
};