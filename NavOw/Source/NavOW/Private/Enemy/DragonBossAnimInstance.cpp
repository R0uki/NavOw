// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/DragonBossAnimInstance.h"

#include "KismetAnimationLibrary.h"
#include "Enemy/DragonBoss.h"
#include "GameFramework/CharacterMovementComponent.h"

class ADragonBoss;

void UDragonBossAnimInstance::NativeUpdateAnimation(float DeltaSeconds)
{
	Super::NativeUpdateAnimation(DeltaSeconds);

	APawn* PawnOwner = TryGetPawnOwner();
	if (!PawnOwner) return;

	if (!DragonBoss)
	{
		DragonBoss = Cast<ADragonBoss>(PawnOwner);
	}

	if (DragonBoss)
	{
		bIsFlying = DragonBoss->GetCharacterMovement()->IsFlying();
		bIsDead = DragonBoss->bIsDead;
		bHasCrashed = DragonBoss->bHasCrashed;
		bIsDescending = DragonBoss->bIsDescending;
		
		FVector Velocity = DragonBoss->GetVelocity();
		FRotator Rotation = DragonBoss->GetActorRotation();
		Speed = Velocity.Size();

		if (Velocity.IsNearlyZero())
		{
			Direction = 0.0f;
		}
		else
		{
			Direction = UKismetAnimationLibrary::CalculateDirection(Velocity, Rotation);
		}
	}
}
