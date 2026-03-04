// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTTask_DragonAttack.h"

#include "AIController.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Enemy/DragonBoss.h"

EBTNodeResult::Type UBTTask_DragonAttack::ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory)
{
	Super::ExecuteTask(OwnerComp, NodeMemory);
	
	ADragonBoss* Dragon = Cast<ADragonBoss>(OwnerComp.GetAIOwner()->GetPawn());
	if (!Dragon) return EBTNodeResult::Failed;

	UDA_DragonAttack* AttackInfo = nullptr;
	EDragonAttack NextAttack = static_cast<EDragonAttack>(OwnerComp.GetBlackboardComponent()->GetValueAsEnum(FName("NextAttack")));
	for (UDA_DragonAttack* Info : Dragon->AttackLibrary)
	{
		if (Info->AttackType == NextAttack)
		{
			AttackInfo = Info;
		}
	}
	if (AttackInfo)
	{
		CachedOwnerComp = &OwnerComp;
		Dragon->OnAttackFinished.AddDynamic(this, &UBTTask_DragonAttack::OnAttackComplete);
		Dragon->LauchAttack(AttackInfo);
		return EBTNodeResult::InProgress;
	}
	
	return EBTNodeResult::Failed;
}

void UBTTask_DragonAttack::OnAttackComplete()
{
	if (CachedOwnerComp)
	{
		AAIController* AIController = CachedOwnerComp->GetAIOwner();
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnAttackFinished.RemoveDynamic(this, &UBTTask_DragonAttack::OnAttackComplete);
		}
		
		FinishLatentTask(*CachedOwnerComp, EBTNodeResult::Succeeded);
	}
}

void UBTTask_DragonAttack::OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory,
	EBTNodeResult::Type TaskResult)
{
	Super::OnTaskFinished(OwnerComp, NodeMemory, TaskResult);
	
	if (AAIController* AIController = OwnerComp.GetAIOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(AIController->GetPawn()))
		{
			Dragon->OnAttackFinished.RemoveDynamic(this, &UBTTask_DragonAttack::OnAttackComplete);
		}
	}
}
