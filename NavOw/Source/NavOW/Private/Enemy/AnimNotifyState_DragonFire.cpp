#include "Enemy/AnimNotifyState_DragonFire.h"
#include "Enemy/DragonBoss.h"

void UAnimNotifyState_DragonFire::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp && MeshComp->GetOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(MeshComp->GetOwner()))
		{
			Dragon->SetFireBreathActive(true);
		}
	}
}

void UAnimNotifyState_DragonFire::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp && MeshComp->GetOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(MeshComp->GetOwner()))
		{
			Dragon->SetFireBreathActive(false);
		}
	}
}