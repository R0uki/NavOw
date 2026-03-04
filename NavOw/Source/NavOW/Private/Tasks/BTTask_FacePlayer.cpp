// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTTask_FacePlayer.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/DragonBoss.h"

EBTNodeResult::Type UBTTask_FacePlayer::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	
	AAIController* AICon = OwnerComp.GetAIOwner();
	ADragonBoss* Dragon = Cast<ADragonBoss>(AICon->GetPawn());
	UBlackboardComponent* BB = OwnerComp.GetBlackboardComponent();
	
	AActor* TargetActor = Cast<AActor>(BB->GetValueAsObject(BlackboardKey.SelectedKeyName));

	if (!Dragon || !TargetActor) return EBTNodeResult::Failed;

	if (Dragon->AttemptTurnToFace(TargetActor))
	{
		CachedOwnerComp = &OwnerComp;
		Dragon->OnTurnFinished.AddDynamic(this, &UBTTask_FacePlayer::OnTurnComplete);
		return EBTNodeResult::InProgress;
	}
	return EBTNodeResult::Succeeded;
}

void UBTTask_FacePlayer::OnTurnComplete()
{
	if (CachedOwnerComp)
	{
		AAIController* AIController = CachedOwnerComp->GetAIOwner();
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnTurnFinished.RemoveDynamic(this, &UBTTask_FacePlayer::OnTurnComplete);
		}
		
		FinishLatentTask(*CachedOwnerComp, EBTNodeResult::Succeeded);
	}
}

void UBTTask_FacePlayer::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
	EBTNodeResult::Type TaskResult)
{
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
	
	if (AAIController* AIController = OwnerComp.GetAIOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnTurnFinished.RemoveDynamic(this, &UBTTask_FacePlayer::OnTurnComplete);
		}
	}
}
