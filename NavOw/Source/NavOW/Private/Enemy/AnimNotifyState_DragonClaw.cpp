#include "Enemy/AnimNotifyState_DragonClaw.h" // Vérifie ton chemin d'include
#include "Enemy/DragonBoss.h"

void UAnimNotifyState_DragonClaw::NotifyBegin(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, float TotalDuration, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp && MeshComp->GetOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(MeshComp->GetOwner()))
		{
			// On passe "bIsLeftClaw" à la fonction
			Dragon->SetClawCollisionActive(true, bIsLeftClaw);
		}
	}
}

void UAnimNotifyState_DragonClaw::NotifyEnd(USkeletalMeshComponent* MeshComp, UAnimSequenceBase* Animation, const FAnimNotifyEventReference& EventReference)
{
	if (MeshComp && MeshComp->GetOwner())
	{
		if (ADragonBoss* Dragon = Cast<ADragonBoss>(MeshComp->GetOwner()))
		{
			Dragon->SetClawCollisionActive(false, bIsLeftClaw);
		}
	}
}