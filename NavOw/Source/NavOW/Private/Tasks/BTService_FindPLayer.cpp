// Fill out your copyright notice in the Description page of Project Settings.


#include "Tasks/BTService_FindPLayer.h"

#include "NavigationSystem.h"
#include "AI/NavigationSystemBase.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Kismet/GameplayStatics.h"

class UNavigationSystemV1;

void UBTService_FindPLayer::TickNode(UBehaviorTreeComponent& OwnerComp, uint8* NodeMemory, float DeltaSeconds)
{
	Super::TickNode(OwnerComp, NodeMemory, DeltaSeconds);

	NavArea = FNavigationSystem::GetCurrent<UNavigationSystemV1>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

	if (NavArea)
	{
		FVector PlayerPosition = GetWorld()->GetFirstPlayerController()->GetPawn()->GetActorLocation();
		FVector TargetLocation;
		
		if (NavArea->K2_GetRandomLocationInNavigableRadius(GetWorld(), PlayerPosition, TargetLocation, 100.0f))
		{
			OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("bIsPlayerReachable"), true);
			return;
		}
	}
	OwnerComp.GetBlackboardComponent()->SetValueAsBool(FName("bIsPlayerReachable"), false);
}
