// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTTask_EndFly.h"

#include "AIController.h"
#include "NavOWCharacter.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/CapsuleComponent.h"
#include "Enemy/DragonBoss.h"

class ADragonBoss;

EBTNodeResult::Type UBTTask_EndFly::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	if (ADragonBoss* Dragon = Cast<ADragonBoss>(OwnerComp.GetAIOwner()->GetPawn()))
	{
		CachedOwnerComp = &OwnerComp;
		Dragon->OnDescendFinished.AddDynamic(this, &UBTTask_EndFly::OnDescendComplete);
		if (ANavOWCharacter* TargetActor = Cast<ANavOWCharacter>(OwnerComp.GetBlackboardComponent()->GetValueAsObject(GetSelectedBlackboardKey())))
		{
			UE_LOG(LogTemp, Warning, TEXT("%f"), TargetActor->GetActorLocation().Z);
			bool isFlyEnding = Dragon->EndFlight(TargetActor->GetActorLocation().Z - TargetActor->GetCapsuleComponent()->GetScaledCapsuleHalfHeight());
			if (isFlyEnding) return EBTNodeResult::InProgress;
			return EBTNodeResult::Succeeded;
		}
	}

	return EBTNodeResult::Failed;
}

void UBTTask_EndFly::OnDescendComplete()
{
	if (CachedOwnerComp)
	{
		AAIController* AIController = CachedOwnerComp->GetAIOwner();
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnDescendFinished.RemoveDynamic(this, &UBTTask_EndFly::OnDescendComplete);
		}
		
		FinishLatentTask(*CachedOwnerComp, EBTNodeResult::Succeeded);
	}
}

void UBTTask_EndFly::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
                                    EBTNodeResult::Type TaskResult)
{
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
	
	AAIController* AIController = OwnerComp.GetAIOwner();
	if (AIController)
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnDescendFinished.RemoveDynamic(this, &UBTTask_EndFly::OnDescendComplete);
		}
	}
}
