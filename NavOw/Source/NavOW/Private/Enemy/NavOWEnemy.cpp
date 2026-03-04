// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/Enemy/NavOWEnemy.h"

#include "NavigationInvokerComponent.h"
#include "Components/CapsuleComponent.h"
#include "Public/Enemy/NavOWAIController.h"

// Sets default values
ANavOWEnemy::ANavOWEnemy()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

	// Crée le composant Invoker
	NavInvokerComponent = CreateDefaultSubobject<UNavigationInvokerComponent>(TEXT("NavInvoker"));
	
	// Configuration par défaut : Génère le navmesh sur 30m autour, le garde en mémoire jusqu'à 50m
	NavInvokerComponent->SetGenerationRadii(3000.f, 5000.f);

	// Indique à l'Unreal d'utiliser notre Controller C++ (que l'on va créer)
	//AIControllerClass = ANavOWAIController::StaticClass();

	// Important : L'IA doit être possédée dès qu'elle apparaît
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	CurrentLife = MaxLife;
}

float ANavOWEnemy::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	if (CurrentLife <= 0) return 0.0f;

	int32 DamageInt = FMath::RoundToInt(DamageAmount);
	CurrentLife -= DamageInt;

	// UE_LOG(LogTemp, Warning, TEXT("Enemy hit! HP: %d"), CurrentLife);

	if (CurrentLife <= 0)
	{
		CurrentLife = 0;
		Die();
	}

	return DamageAmount;
}

void ANavOWEnemy::Die()
{
	// Comportement par défaut pour les ennemis normaux (Ragdoll simple ou destruction)
	// Ici, on fait juste disparaitre pour l'instant, ou un ragdoll simple
    
	// Ragdoll
	GetMesh()->SetCollisionProfileName(TEXT("Ragdoll"));
	GetMesh()->SetSimulatePhysics(true);
	GetCapsuleComponent()->SetCollisionEnabled(ECollisionEnabled::NoCollision);
    
	// Détruire l'acteur après 5 secondes pour nettoyer
	SetLifeSpan(5.0f);
}
