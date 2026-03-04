// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_DragonAttack.generated.h"

/**
 * 
 */
UCLASS()
class NAVOW_API UBTTask_DragonAttack : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
public:
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:
	UFUNCTION()
	void OnAttackComplete();
	
	UPROPERTY()
	UBehaviorTreeComponent* CachedOwnerComp;
	
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
    
	FDelegateHandle DelegateHandle;
};
