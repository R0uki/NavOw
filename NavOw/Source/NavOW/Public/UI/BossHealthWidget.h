// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Enemy/DragonBoss.h"
#include "BossHealthWidget.generated.h"

class UProgressBar;
class UTextBlock;

UCLASS()
class NAVOW_API UBossHealthWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category = "UI")
	void AssignBoss(ADragonBoss* Boss);

	UFUNCTION(BlueprintCallable, Category = "UI")
	void UpdateHealth(int32 CurrentHealth, int32 MaxHealth);

protected:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UProgressBar> HealthBar;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> HealthText;

	UFUNCTION()
	void OnBossHealthChanged(int32 CurrentHealth, int32 MaxHealth);
};