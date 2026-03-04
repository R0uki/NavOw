// Fill out your copyright notice in the Description page of Project Settings.


#include "Public/Enemy/NavOWAIController.h"
#include "Public/Enemy/NavOWEnemy.h"
#include "BehaviorTree/BehaviorTree.h"
#include "BehaviorTree/BehaviorTreeComponent.h"
#include "BehaviorTree/BlackboardComponent.h"

// Sets default values
ANavOWAIController::ANavOWAIController()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	BehaviorTreeComponent = CreateDefaultSubobject<UBehaviorTreeComponent>(TEXT("BehaviorTreeComponent"));
	BlackboardComponent = CreateDefaultSubobject<UBlackboardComponent>(TEXT("BlackboardComponent"));
}


void ANavOWAIController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// On vérifie si le Pawn est bien notre classe d'ennemi
	if (ANavOWEnemy* Enemy = Cast<ANavOWEnemy>(InPawn))
	{
		// 2. On vérifie s'il a un Behavior Tree assigné
		if (Enemy->BehaviorTree)
		{
			// 3. On initialise la mémoire (Blackboard)
			if (Enemy->BehaviorTree->BlackboardAsset)
			{
				BlackboardComponent->InitializeBlackboard(*Enemy->BehaviorTree->BlackboardAsset);
				
			}

			// 4. On lance l'arbre
			BehaviorTreeComponent->StartTree(*Enemy->BehaviorTree);
		}
	}
}


void ANavOWAIController::OnUnPossess()
{
	Super::OnUnPossess();

	if (BehaviorTreeComponent)
	{
		BehaviorTreeComponent->StopTree();
	}
}


