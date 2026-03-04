#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "NavOWEnemy.generated.h"

class UNavigationInvokerComponent;
class UBehaviorTree; // Forward declaration

UCLASS()
class NAVOW_API ANavOWEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	ANavOWEnemy();

	/** L'Asset Behavior Tree spécifique à ce type d'ennemi */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	TObjectPtr<UBehaviorTree> BehaviorTree;

	/** Composant Open World (NavMesh dynamique) */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	TObjectPtr<UNavigationInvokerComponent> NavInvokerComponent;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	int32 MaxLife = 50;

	UPROPERTY(BlueprintReadOnly, Category = "Health")
	int32 CurrentLife;

public:
	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void Die();
};