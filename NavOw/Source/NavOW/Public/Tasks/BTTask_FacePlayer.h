// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_FacePlayer.generated.h"

/**
 * 
 */
UCLASS()
class NAVOW_API UBTTask_FacePlayer : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

protected:

	UFUNCTION()
	void OnTurnComplete();
	
	UPROPERTY()
	UBehaviorTreeComponent* CachedOwnerComp;
	
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
    
	FDelegateHandle DelegateHandle;
	
};
