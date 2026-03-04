#include "Enemy/AnimNotifyState_DragonBite.h"
#include "Enemy/DragonBoss.h"

void UAnimNotifyState_DragonBite::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp && MeshComp->GetOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(MeshComp->GetOwner()))
		{
			// On active la hitbox au début de la morsure
			Dragon->SetJawCollisionActive(true);
		}
	}
}

void UAnimNotifyState_DragonBite::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp && MeshComp->GetOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(MeshComp->GetOwner()))
		{
			// On désactive la hitbox quand la morsure est finie
			Dragon->SetJawCollisionActive(false);
		}
	}
}