// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTTask_FindPlayer.h"

#include "BehaviorTree/BlackboardComponent.h"

EBTNodeResult::Type UBTTask_FindPlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	
	if (APawn* Player = GetWorld()->GetFirstPlayerController()->GetPawn())
	{
		OwnerComp.GetBlackboardComponent()->SetValueAsObject(FName("TargetActor"), Player);
		return EBTNodeResult::Succeeded;
	}
	
	return EBTNodeResult::Failed;
}
