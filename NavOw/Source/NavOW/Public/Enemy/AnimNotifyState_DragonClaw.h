#pragma once

#include "CoreMinimal.h"
#include "Animation/AnimNotifies/AnimNotifyState.h"
#include "AnimNotifyState_DragonClaw.generated.h"

UCLASS()
class NAVOW_API UAnimNotifyState_DragonClaw : public UAnimNotifyState
{
	GENERATED_BODY()

public:
	// Cette variable apparaîtra dans l'éditeur d'animation !
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Config")
	bool bIsLeftClaw = true; 

	virtual void NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference) override;
	virtual void NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference) override;
};