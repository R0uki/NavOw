// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/TimelineComponent.h"
#include "DataAsset/DA_DragonAttack.h"
#include "Enemy/NavOWEnemy.h"
#include "MotionWarpingComponent.h"
#include "Components/AudioComponent.h"
#include "DragonBoss.generated.h"

class UBossHealthWidget;
class USphereComponent;
class UWidgetComponent;
class UBlackboardComponent;
class UTimelineComponent;
/**
 * 
 */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnFlightStateChanged);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAttackFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnTurnFinished);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnBossHealthChanged, int32, CurrentHealth, int32, MaxHealth);

UCLASS()
class NAVOW_API ADragonBoss : public ANavOWEnemy
{
	GENERATED_BODY()
	
protected:
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Flight")
	float FlyHeight = 600.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Flight")
	float MeshOffsetZ = 0.f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Flight")
	UTimelineComponent* FlightTimeline;

	UPROPERTY(EditAnywhere, Category = "Flight")
	UCurveFloat* FlightCurve;

	float StartZ;
	float EndZ;
	FOnTimelineFloat InterpFunction;
	FOnTimelineEvent TimelineFinished;

	UFUNCTION()
	void HandleFlightProgress(float Value);
	
	UFUNCTION()
	void OnFlightFinished();

	virtual void Die() override;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UBossHealthWidget> BossWidgetClass;

	UPROPERTY()
	TObjectPtr<UBossHealthWidget> BossWidgetInstance;

	UPROPERTY(VisibleAnywhere, Category = "Range")
	TObjectPtr<USphereComponent> RangeSphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Range")
	float SphereRadius;

	UFUNCTION()
	void OnRangeOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnRangeOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
	
	void PlayAttack(UAnimMontage* AttackMontage);

	UFUNCTION()
	void OnMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UBoxComponent* JawCollisionBox;


	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hitbox")
	class UBoxComponent* BodyCollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hitbox")
	class UBoxComponent* LeftWingCollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Hitbox")
	class UBoxComponent* RightWingCollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UBoxComponent* LeftClawCollisionBox;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UBoxComponent* RightClawCollisionBox;

	/* Anim Montage */

	UPROPERTY(EditAnywhere, Category = "Animations")
	UAnimMontage* TurnLeftMontage;

	UPROPERTY(EditAnywhere, Category = "Animations")
	UAnimMontage* TurnRightMontage;

	UPROPERTY(EditAnywhere, Category = "Animations")
	UAnimMontage* DeathMontage_Ground;

	UPROPERTY(EditAnywhere, Category = "Animations")
	UAnimMontage* DeathMontage_Air;
	

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UStaticMeshComponent* FireBreathCone;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	class UParticleSystemComponent* FireParticleComp;


	UFUNCTION()
	void OnFireBreathOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
							 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
							 bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnClawOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
							UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
							bool bFromSweep, const FHitResult& SweepResult);
	

	UFUNCTION()
	void OnJawOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
						   UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
						   bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnTurnMontageEnded(UAnimMontage* Montage, bool bInterrupted);

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UMotionWarpingComponent* MotionWarpingComp;

	// Le nom qu'on utilisera dans l'anim notify (ex: "FaceTarget")
	FName WarpTargetName = FName("FaceTarget");

	void FinalizeDeath();


	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio")
	USoundBase* WingFlapSound; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio")
	USoundBase* FireBreathSound; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio")
	USoundBase* BiteSound; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio")
	USoundBase* ClawSound; 

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Audio")
	USoundBase* DeathSound; 

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio")
	UAudioComponent* WingAudioComp;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Audio")
	UAudioComponent* FireAudioComp;

	UPROPERTY(EditAnywhere, Category = "UI")
	TSubclassOf<UUserWidget> VictoryWidgetClass;

	UPROPERTY()
	TObjectPtr<UUserWidget> VictoryWidgetInstance;
	
	
public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "State")
	bool bIsDescending = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "State")
	bool bIsDead = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "State")
	bool bHasCrashed = false;
	
	UPROPERTY(EditAnywhere, Category = "Combat")
	TArray<UDA_DragonAttack*> AttackLibrary;

	UPROPERTY(EditAnywhere, Category = "Combat")
	float MinAngleToTurn = 45.0f;
	
	/* Events */
	UPROPERTY(BlueprintAssignable)
	FOnFlightStateChanged OnAscendFinished;

	UPROPERTY(BlueprintAssignable)
	FOnFlightStateChanged OnDescendFinished;
	
	UPROPERTY(BlueprintAssignable)
	FOnAttackFinished OnAttackFinished;

	UPROPERTY(BlueprintAssignable)
	FOnTurnFinished OnTurnFinished;
	
	ADragonBoss();
	
	void StartFlight();

	bool EndFlight(float TargetZ);

	virtual void BeginPlay() override;

	UPROPERTY(BlueprintAssignable, Category = "Events")
	FOnBossHealthChanged OnHealthChanged;

	virtual float TakeDamage(float DamageAmount, struct FDamageEvent const& DamageEvent, class AController* EventInstigator, AActor* DamageCauser) override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly)
	UWidgetComponent* HealthWidgetComp;

	EDragonAttack ChooseBestAttack(AActor* TargetActor);

	void LauchAttack(UDA_DragonAttack* AttackInfo);

	bool AttemptTurnToFace(AActor* TargetActor);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetJawCollisionActive(bool bActive);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetClawCollisionActive(bool bActive, bool bIsLeft);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void SetFireBreathActive(bool bActive);
};
