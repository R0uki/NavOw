// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTask_StartFly.generated.h"

/**
 * 
 */
UCLASS()
class NAVOW_API UBTTask_StartFly : public UBTTask_BlackboardBase
{
	GENERATED_BODY()

public:
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;
	
protected:
	// La fonction qui sera appelée quand le dragon aura fini de monter
	UFUNCTION()
	void OnAscendComplete();

	// On garde une référence pour pouvoir appeler FinishLatentTask plus tard
	UPROPERTY()
	UBehaviorTreeComponent* CachedOwnerComp;
    
	// Pour nettoyer le delegate si la task est interrompue brutalement
	virtual void OnTaskFinished(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, EBTNodeResult::Type TaskResult) override;
    
	FDelegateHandle DelegateHandle;
	
};
