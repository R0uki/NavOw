// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTService_ChooseNextAttack.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/DragonBoss.h"
#include "Enemy/DataAsset/DA_DragonAttack.h"

class ADragonBoss;

void UBTService_ChooseNextAttack::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);
	
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return;

	ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn());
	if (!Dragon) return;

	APawn* PlayerActor = GetWorld()->GetFirstPlayerController()->GetPawn();
	if (!PlayerActor) return;
	
	EDragonAttack BestAttack = Dragon->ChooseBestAttack(PlayerActor);
	
	UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent();
	if (Blackboard)
	{
		Blackboard->SetValueAsEnum(FName("NextAttack"), static_cast<uint8>(BestAttack));
	}
}
