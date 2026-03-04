// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTTask_StartFly.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/DragonBoss.h"

EBTNodeResult::Type UBTTask_StartFly::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (ADragonBoss* Dragon = Cast<ADragonBoss>(OwnerComp.GetAIOwner()->GetPawn()))
	{
		CachedOwnerComp = &OwnerComp;
		Dragon->OnAscendFinished.AddDynamic(this, &UBTTask_StartFly::OnAscendComplete);
		Dragon->StartFlight();
		return EBTNodeResult::InProgress;
	}
	return EBTNodeResult::Failed;
}

void UBTTask_StartFly::OnAscendComplete()
{
	if (CachedOwnerComp)
	{
		AAIController* AIController = CachedOwnerComp->GetAIOwner();
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnAscendFinished.RemoveDynamic(this, &UBTTask_StartFly::OnAscendComplete);
		}
		
		FinishLatentTask(*CachedOwnerComp, EBTNodeResult::Succeeded);
	}
}

void UBTTask_StartFly::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
	EBTNodeResult::Type TaskResult)
{
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
	
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController)
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnAscendFinished.RemoveDynamic(this, &UBTTask_StartFly::OnAscendComplete);
		}
	}
}
