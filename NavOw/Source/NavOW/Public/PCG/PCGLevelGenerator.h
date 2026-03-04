#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "PCGComponent.h"
#include "Blueprint/UserWidget.h"
#include "PCGLevelGenerator.generated.h"

UCLASS()
class NAVOW_API APCGLevelGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	APCGLevelGenerator();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override; // Pour nettoyer l'event

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> LoadingWidgetClass;

	UPROPERTY(EditInstanceOnly, Category = "PCG")
	TObjectPtr<AActor> TargetPCGActor;

	// Fonction différée pour appliquer la graine en toute sécurité
	UFUNCTION()
	void ApplySeedAndGenerate();

private:
	UPROPERTY()
	UUserWidget* LoadingWidgetInstance;

	UPROPERTY()
	UPCGComponent* TargetComponent;

	void OnGenerationComplete(UPCGComponent* Component);

	// Ajoutez un booléen pour suivre l'état
	bool bIsWaitingForGeneration = false;

	virtual void Tick(float DeltaTime) override;
};