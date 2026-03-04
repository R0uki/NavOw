// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimInstance.h"
#include "DragonBossAnimInstance.generated.h"

/**
 * 
 */
UCLASS()
class NAVOW_API UDragonBossAnimInstance : public UAnimInstance
{
	GENERATED_BODY()

public:
	virtual void NativeUpdateAnimation(float DeltaSeconds) override;

protected:
	UPROPERTY(BlueprintReadOnly, Category = "References")
	class ADragonBoss* DragonBoss;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dragon State")
	bool bIsFlying;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dragon State")
	bool bIsDescending;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dragon State")
	bool bIsDead;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Dragon State")
	bool bHasCrashed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dragon Data")
	float Speed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Dragon Data")
	float Direction;
};
