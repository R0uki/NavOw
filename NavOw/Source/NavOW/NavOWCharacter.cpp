// Copyright Epic Games, Inc. All Rights Reserved.

#include "NavOWCharacter.h"
#include "Animation/AnimInstance.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "EnhancedInputComponent.h"
#include "InputActionValue.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "NavOW.h"
#include "NavOWGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/GameModeBase.h"
#include "Blueprint/UserWidget.h"
#include "Enemy/NavOWEnemy.h"

ANavOWCharacter::ANavOWCharacter()
{
	// Set size for collision capsule
	GetCapsuleComponent()->InitCapsuleSize(55.f, 96.0f);
	
	// Create the first person mesh that will be viewed only by this character's owner
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));

	FirstPersonMesh->SetupAttachment(GetMesh());
	FirstPersonMesh->SetOnlyOwnerSee(true);
	FirstPersonMesh->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::FirstPerson;
	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));

	// Create the Camera Component	
	FirstPersonCameraComponent = CreateDefaultSubobject<UCameraComponent>(TEXT("First Person Camera"));
	FirstPersonCameraComponent->SetupAttachment(FirstPersonMesh, FName("head"));
	FirstPersonCameraComponent->SetRelativeLocationAndRotation(FVector(-2.8f, 5.89f, 0.0f), FRotator(0.0f, 90.0f, -90.0f));
	FirstPersonCameraComponent->bUsePawnControlRotation = true;
	FirstPersonCameraComponent->bEnableFirstPersonFieldOfView = true;
	FirstPersonCameraComponent->bEnableFirstPersonScale = true;
	FirstPersonCameraComponent->FirstPersonFieldOfView = 70.0f;
	FirstPersonCameraComponent->FirstPersonScale = 0.6f;

	// configure the character comps
	GetMesh()->SetOwnerNoSee(true);
	GetMesh()->FirstPersonPrimitiveType = EFirstPersonPrimitiveType::WorldSpaceRepresentation;

	GetCapsuleComponent()->SetCapsuleSize(34.0f, 96.0f);

	// Configure character movement
	GetCharacterMovement()->BrakingDecelerationFalling = 1500.0f;
	GetCharacterMovement()->AirControl = 0.5f;
	GetCharacterMovement()->MaxWalkSpeed = MaxStandardWalkSpeed;


	CurrentLife = MaxLife;

	SK_Gun = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Gun"));

	
}

void ANavOWCharacter::BeginPlay()
{
	Super::BeginPlay();

	const FAttachmentTransformRules AttachmentRule(EAttachmentRule::SnapToTarget, false);
	SK_Gun->AttachToComponent(FirstPersonMesh, AttachmentRule, TEXT("HandGrip_R"));

	if (IsLocallyControlled() && PlayerHUDClass)
	{
		APlayerController* PC = Cast<APlayerController>(GetController());
		if (PC)
		{
			PlayerHUDInstance = CreateWidget<UPlayerHealthWidget>(PC, PlayerHUDClass);
			if (PlayerHUDInstance)
			{
				PlayerHUDInstance->AddToViewport();
				PlayerHUDInstance->UpdateHealth(CurrentLife, MaxLife);
			}
		}
	}
}

void ANavOWCharacter::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (PlayerHUDInstance)
	{
		PlayerHUDInstance->RemoveFromParent();
		PlayerHUDInstance = nullptr;
	}
    
	Super::EndPlay(EndPlayReason);
}

void ANavOWCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{	
	// Set up action bindings
	if (UEnhancedInputComponent* EnhancedInputComponent = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Jumping
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Started, this, &ANavOWCharacter::DoJumpStart);
		EnhancedInputComponent->BindAction(JumpAction, ETriggerEvent::Completed, this, &ANavOWCharacter::DoJumpEnd);

		// Moving
		EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ANavOWCharacter::MoveInput);

		// Looking/Aiming
		EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ANavOWCharacter::LookInput);
		EnhancedInputComponent->BindAction(MouseLookAction, ETriggerEvent::Triggered, this, &ANavOWCharacter::LookInput);

		if(FireAction)
		{
			EnhancedInputComponent->BindAction(FireAction, ETriggerEvent::Started, this, &ANavOWCharacter::DoFire);
		}

		if(AimAction)
		{
			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Started, this, &ANavOWCharacter::AimInputStart);
			EnhancedInputComponent->BindAction(AimAction, ETriggerEvent::Completed, this, &ANavOWCharacter::AimInputEnd);
		}
	}
	else
	{
		UE_LOG(LogNavOW, Error, TEXT("'%s' Failed to find an Enhanced Input Component! This template is built to use the Enhanced Input system. If you intend to use the legacy system, then you will need to update this C++ file."), *GetNameSafe(this));
	}
}


void ANavOWCharacter::MoveInput(const FInputActionValue& Value)
{
	// get the Vector2D move axis
	FVector2D MovementVector = Value.Get<FVector2D>();

	// pass the axis values to the move input
	DoMove(MovementVector.X, MovementVector.Y);

}

void ANavOWCharacter::LookInput(const FInputActionValue& Value)
{
	// get the Vector2D look axis
	FVector2D LookAxisVector = Value.Get<FVector2D>();

	// pass the axis values to the aim input
	DoAim(LookAxisVector.X, LookAxisVector.Y);

}

void ANavOWCharacter::DoAim(float Yaw, float Pitch)
{
	if (GetController())
	{
		// pass the rotation inputs
		AddControllerYawInput(Yaw);
		AddControllerPitchInput(Pitch);
	}
}

void ANavOWCharacter::DoMove(float Right, float Forward)
{
	if (GetController())
	{
		// pass the move inputs
		AddMovementInput(GetActorRightVector(), Right);
		AddMovementInput(GetActorForwardVector(), Forward);
	}
}

void ANavOWCharacter::DoJumpStart()
{
	// pass Jump to the character
	Jump();
}

void ANavOWCharacter::DoJumpEnd()
{
	// pass StopJumping to the character
	StopJumping();
}

void ANavOWCharacter::DoFire()
{
	if (ShootMontage != nullptr)
	{
		UAnimInstance* AnimInstance = FirstPersonMesh->GetAnimInstance();
		if (AnimInstance != nullptr)
		{
			AnimInstance->Montage_Play(ShootMontage, 1.f);
		}
	}

	if (FireSound != nullptr)
	{
		UGameplayStatics::PlaySoundAtLocation(this, FireSound, GetActorLocation());
	}

	if (!FirstPersonCameraComponent) return;

	FVector Start = FirstPersonCameraComponent->GetComponentLocation();
	FVector ForwardVector = FirstPersonCameraComponent->GetForwardVector();
	FVector End = Start + (ForwardVector * 10000.0f);

	FHitResult HitResult;
	FCollisionQueryParams QueryParams;
	QueryParams.AddIgnoredActor(this);
	
	if(SK_Gun) QueryParams.AddIgnoredComponent(SK_Gun);

	if (GetWorld()->LineTraceSingleByChannel(HitResult, Start, End, ECC_Visibility, QueryParams))
	{
		//  Debug line to visualize the trace
		//DrawDebugLine(GetWorld(), Start, HitResult.Location, FColor::Red, false, 2.0f, 0, 5.0f);

		// draw a debut line form the Muzzle socket of the weapon
		FVector MuzzleLocation = SK_Gun->GetSocketLocation(FName("Muzzle"));
		DrawDebugLine(GetWorld(), MuzzleLocation, HitResult.Location, FColor::Blue, false, 2.0f, 0, 5.0f);
		
		//GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Shoot")));
		if (AActor* HitActor = HitResult.GetActor())
		{
			if (HitActor->IsA(ANavOWEnemy::StaticClass()))
			{
				//GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Green, FString::Printf(TEXT("Hit Actor: %s"), *HitActor->GetName()));

				UGameplayStatics::ApplyDamage(HitActor, 25.0f, GetController(), this, UDamageType::StaticClass());
			}
			//GEngine->AddOnScreenDebugMessage(-1, 2.0f, FColor::Red, FString::Printf(TEXT("NOT ENENMY : Hit Actor: %s"), *HitActor->GetName()));

		}
	}
}

float ANavOWCharacter::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (CurrentLife <= 0) return 0.0f;

	int32 DamageInt = FMath::RoundToInt(DamageAmount);
	CurrentLife -= DamageInt;

	UE_LOG(LogNavOW, Log, TEXT("Player Health: %d"), CurrentLife);

	if (PlayerHUDInstance)
	{
		PlayerHUDInstance->UpdateHealth(CurrentLife, MaxLife);
	}
    
	if(OnHealthChanged.IsBound())
	{
		OnHealthChanged.Broadcast(CurrentLife, MaxLife);
	}

	if (CurrentLife <= 0)
	{
		CurrentLife = 0;
		Die();
	}

	return DamageAmount;
}

void ANavOWCharacter::Die()
{
	USkeletalMeshComponent* Mesh3P = GetMesh();
	if (Mesh3P)
	{
		Mesh3P->SetCollisionProfileName(TEXT("Ragdoll"));
		Mesh3P->SetSimulatePhysics(true);
	}
    
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	if(GetCharacterMovement())
	{
		GetCharacterMovement()->StopMovementImmediately();
		GetCharacterMovement()->DisableMovement();
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		DisableInput(PC);

		if (ANavOWGameMode* GM = Cast<ANavOWGameMode>(GetWorld()->GetAuthGameMode()))
		{
			GM->StopAmbientMusic();
		}

		if (DeathSound)
		{
			UGameplayStatics::PlaySound2D(this, DeathSound);
		}

		if (GameOverWidgetClass)
		{
			GameOverWidgetInstance = CreateWidget<UUserWidget>(PC, GameOverWidgetClass);
			if (GameOverWidgetInstance)
			{
				GameOverWidgetInstance->AddToViewport();

				FInputModeUIOnly InputMode;
				InputMode.SetWidgetToFocus(GameOverWidgetInstance->TakeWidget());
				InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
                
				PC->SetInputMode(InputMode);
				PC->SetShowMouseCursor(true);
			}
		}
	}
}

void ANavOWCharacter::PerformRespawn()
{
    if (APlayerController* PC = Cast<APlayerController>(GetController()))
    {
        if (AGameModeBase* GM = GetWorld()->GetAuthGameMode())
        {
            GM->RestartPlayer(PC);
        }
    }
    Destroy();
}

void ANavOWCharacter::AimInputStart()
{
	GetCharacterMovement()->MaxWalkSpeed = MaxAimingWalkSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = false;
	bUseControllerRotationYaw = true;
	bIsAiming = true;
	OnAimStarted.Broadcast();
}

void ANavOWCharacter::AimInputEnd()
{
	GetCharacterMovement()->MaxWalkSpeed = MaxStandardWalkSpeed;
	GetCharacterMovement()->bOrientRotationToMovement = true;
	bUseControllerRotationYaw = false;
	bIsAiming = false;
	OnAimEnded.Broadcast();
}

