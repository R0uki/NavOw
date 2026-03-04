// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "NavOWGameMode.generated.h"

/**
 *  Simple GameMode for a first person game
 */
UCLASS(abstract)
class ANavOWGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ANavOWGameMode();
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* BackgroundMusic;

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void StartAmbientMusic();

	UFUNCTION(BlueprintCallable, Category = "Audio")
	void StopAmbientMusic();
        
protected:
    UPROPERTY()
    UAudioComponent* MusicAudioComp;
};



