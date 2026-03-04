// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "DA_DragonAttack.generated.h"

/**
 * 
 */

UENUM(BlueprintType)
enum class EDragonAttack : uint8
{
	None, // Default, chase player on ground
	Bite,
	Claw,
	SpreadFireGround,
	LeftClaw,
	RightClaw
};

UCLASS()
class NAVOW_API UDA_DragonAttack : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	EDragonAttack AttackType;
	
	UPROPERTY(EditAnywhere)
	float MinRange;

	UPROPERTY(EditAnywhere)
	float MaxRange;

	UPROPERTY(EditAnywhere)
	UAnimMontage* Montage;

	UPROPERTY(EditAnywhere)
	float Cooldown;
	
	float LastTimeUsed = -999.0f;
	
};
