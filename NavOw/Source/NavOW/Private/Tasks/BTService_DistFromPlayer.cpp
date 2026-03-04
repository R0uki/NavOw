// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTService_DistFromPlayer.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/DragonBoss.h"

void UBTService_DistFromPlayer::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	AAIController* AIController = OwnerComp.GetAIOwner();
	if (!AIController) return;

	ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn());
	if (!Dragon) return;

	APawn* PlayerActor = GetWorld()->GetFirstPlayerController()->GetPawn();
	if (!PlayerActor) return;
	
	if (UBlackboardComponent* Blackboard = OwnerComp.GetBlackboardComponent())
	{
		float Dist = Dragon->GetDistanceTo(PlayerActor);
		Blackboard->SetValueAsFloat(FName("DistFromPlayer"), Dist);
	}
}
