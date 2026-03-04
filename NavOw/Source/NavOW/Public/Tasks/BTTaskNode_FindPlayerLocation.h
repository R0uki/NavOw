// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BehaviorTree/Tasks/BTTask_BlackboardBase.h"
#include "BTTaskNode_FindPlayerLocation.generated.h"

/**
 * 
 */
UCLASS()
class NAVOW_API UBTTaskNode_FindPlayerLocation : public UBTTask_BlackboardBase
{
	GENERATED_BODY()
	
	virtual EBTNodeResult::Type ExecuteTask(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory) override;

	FVector TargetLocation;

	class UNavigationSystemV1* NavArea;
};
