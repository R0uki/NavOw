// Fill out your copyright notice in the Description page of Project Settings.


#include "Enemy/DragonBoss.h"

#include "BrainComponent.h"
#include "NavOWGameMode.h"
#include "BehaviorTree/BlackboardComponent.h"
#include "Components/SphereComponent.h"
#include "Components/WidgetComponent.h"
#include "Enemy/NavOWAIController.h"
#include "Kismet/GameplayStatics.h"
#include "UI/BossHealthWidget.h"
#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Particles/ParticleSystemComponent.h"

ADragonBoss::ADragonBoss()
{
	PrimaryActorTick.bCanEverTick = true; 
	PrimaryActorTick.bStartWithTickEnabled = true;
	
	FlightTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("FlightTimeline"));

	CurrentLife = MaxLife;

	RangeSphere = CreateDefaultSubobject<USphereComponent>(TEXT("RangeSphere"));
	RangeSphere->SetupAttachment(RootComponent);
	RangeSphere->SetSphereRadius(SphereRadius);

	MotionWarpingComp = CreateDefaultSubobject<UMotionWarpingComponent>(TEXT("MotionWarpingComp"));


	// -------------------------------------------------------------------------
    // 1. BOX D'ATTAQUE (Mâchoire)
    // -------------------------------------------------------------------------
    JawCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("JawCollisionBox"));
    JawCollisionBox->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_-Head"));
    JawCollisionBox->SetBoxExtent(FVector(40.f, 40.f, 40.f));
    // Overlap pour détecter le joueur sans bloquer ses mouvements
    JawCollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic")); 
    // Désactivé par défaut (activé via AnimNotify pendant l'attaque)
    JawCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision);


    // -------------------------------------------------------------------------
    // 2. BOXES DE DÉGÂTS (Corps & Ailes)
    // -------------------------------------------------------------------------
    // Pour que le LineTrace du joueur fonctionne, il faut bloquer la "Visibility"
    // On utilise "BlockAllDynamic" ou un profil personnalisé qui bloque Visibility.
    
    // --- Corps (Spine) ---
    BodyCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("BodyCollisionBox"));
    BodyCollisionBox->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_-Spine1"));
    BodyCollisionBox->SetBoxExtent(FVector(100.f, 80.f, 80.f)); // Assez gros pour le torse
    BodyCollisionBox->SetCollisionProfileName(TEXT("BlockAllDynamic")); 

    // --- Aile Gauche (Forearm) ---
    LeftWingCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("LeftWingCollisionBox"));
    LeftWingCollisionBox->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_WING_L_HAND"));
    LeftWingCollisionBox->SetBoxExtent(FVector(150.f, 80.f, 20.f)); // Plat et large
    LeftWingCollisionBox->SetCollisionProfileName(TEXT("BlockAllDynamic"));

    // --- Aile Droite (Forearm) ---
    RightWingCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("RightWingCollisionBox"));
    RightWingCollisionBox->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_WING_R_HAND"));
    RightWingCollisionBox->SetBoxExtent(FVector(150.f, 80.f, 20.f));
    RightWingCollisionBox->SetCollisionProfileName(TEXT("BlockAllDynamic"));

	// --- GRIFFE GAUCHE ---
	LeftClawCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("LeftClawCollisionBox"));
	// On attache à "L-Hand" (le poignet) vu dans ton image
	LeftClawCollisionBox->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_-L-Hand"));
	LeftClawCollisionBox->SetBoxExtent(FVector(30.f, 30.f, 30.f)); 
	LeftClawCollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	LeftClawCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision); // Désactivé par défaut

	// --- GRIFFE DROITE ---
	RightClawCollisionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("RightClawCollisionBox"));
	RightClawCollisionBox->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_-R-Hand"));
	RightClawCollisionBox->SetBoxExtent(FVector(30.f, 30.f, 30.f));
	RightClawCollisionBox->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RightClawCollisionBox->SetCollisionEnabled(ECollisionEnabled::NoCollision); // Désactivé par défaut

	// 1. Le Cône de Collision
	FireBreathCone = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("FireBreathCone"));
	// On attache à Ponytail1 comme demandé. Note: Tu devras peut-être ajuster la rotation dans le Blueprint.
	FireBreathCone->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_-Head"));
	FireBreathCone->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	FireBreathCone->SetCollisionEnabled(ECollisionEnabled::NoCollision); // Éteint par défaut
	// Astuce : Rends le invisible en jeu si tu veux juste la collision
	FireBreathCone->SetVisibility(false); 
	// Important : Dans le BP, n'oublie pas d'assigner le mesh "Cone" (Engine Content) à ce composant !

	// 2. Le Système de Particules (Cascade)
	FireParticleComp = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("FireParticleComp"));
	FireParticleComp->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_-Head")); // Le feu sort mieux de la bouche (Head)
	// Mais si tu préfères Ponytail1 pour suivre le cône, change "Head" par "Ponytail1" ci-dessus.
	FireParticleComp->bAutoActivate = false; // Éteint par défaut


	WingAudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("WingAudioComp"));
	WingAudioComp->SetupAttachment(RootComponent);
	WingAudioComp->bAutoActivate = false; 

	FireAudioComp = CreateDefaultSubobject<UAudioComponent>(TEXT("FireAudioComp"));
	FireAudioComp->SetupAttachment(GetMesh(), FName("MOUNTAIN_DRAGON_-Head")); 
	FireAudioComp->bAutoActivate = false;
}

void ADragonBoss::BeginPlay()
{
	Super::BeginPlay();

	CurrentLife = MaxLife;
	MeshOffsetZ = GetMesh()->GetRelativeLocation().Z;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->RotationRate = FRotator(0.0f, 540.0f, 0.0f);
	bUseControllerRotationYaw = false;
	bIsDescending = false;
	bIsDead = false;
	bHasCrashed = false;
	
	if (FlightCurve)
	{
		// On lie la fonction "HandleFlightProgress" à la mise à jour de la timeline
		InterpFunction.BindUFunction(this, FName("HandleFlightProgress"));
		FlightTimeline->AddInterpFloat(FlightCurve, InterpFunction);

		// Optionnel : On lie la fonction de fin
		TimelineFinished.BindUFunction(this, FName("OnFlightFinished"));
		FlightTimeline->SetTimelineFinishedFunc(TimelineFinished);
        
		// La timeline ne doit pas boucler
		FlightTimeline->SetLooping(false);
	}

	if (HealthWidgetComp) // Si tu as un composant widget sur le boss
	{
		// On récupère l'objet widget réel
		if (UBossHealthWidget* BossWidget = Cast<UBossHealthWidget>(HealthWidgetComp->GetUserWidgetObject()))
		{
			BossWidget->AssignBoss(this);
			BossWidget->UpdateHealth(CurrentLife, MaxLife); // Force l'affichage initial
		}
	}

	if (RangeSphere)
	{
		RangeSphere->OnComponentBeginOverlap.AddDynamic(this, &ADragonBoss::OnRangeOverlapBegin);
		RangeSphere->OnComponentEndOverlap.AddDynamic(this, &ADragonBoss::OnRangeOverlapEnd);
	}

	if (JawCollisionBox)
	{
		JawCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ADragonBoss::OnJawOverlapBegin);
	}

	if (LeftClawCollisionBox)
	{
		LeftClawCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ADragonBoss::OnClawOverlapBegin);
	}
	if (RightClawCollisionBox)
	{
		RightClawCollisionBox->OnComponentBeginOverlap.AddDynamic(this, &ADragonBoss::OnClawOverlapBegin);
	}
	
	if (FireBreathCone)
	{
		FireBreathCone->OnComponentBeginOverlap.AddDynamic(this, &ADragonBoss::OnFireBreathOverlap);
	}
	if (WingAudioComp && WingFlapSound)
	{
		WingAudioComp->SetSound(WingFlapSound);
	}

	if (FireAudioComp && FireBreathSound)
	{
		FireAudioComp->SetSound(FireBreathSound);
	}
}

void ADragonBoss::HandleFlightProgress(float Value)
{
	float NewZ = FMath::Lerp(StartZ, EndZ, Value);
	FVector NewLocation = GetMesh()->GetRelativeLocation();
	NewLocation.Z = NewZ;
	GetMesh()->SetRelativeLocation(NewLocation);
}

void ADragonBoss::OnFlightFinished()
{
	if (bIsDead)
	{
		bHasCrashed = true;
		FlightTimeline->SetPlayRate(1.0f);
		FinalizeDeath();
		return;
	}
	
	if (ANavOWAIController* OWCOntroller = Cast<ANavOWAIController>(GetController()))
	{
		UBlackboardComponent* BlackboardComp = OWCOntroller->GetBlackboardComponent();
		bool isFlyingUp = StartZ < EndZ;
		bIsDescending = false;
		if (BlackboardComp)
		{
			if (isFlyingUp)
			{
				OnAscendFinished.Broadcast();
			} else
			{
				GetCharacterMovement()->SetMovementMode(MOVE_NavWalking);
				OnDescendFinished.Broadcast();
			}
		}
	}
}

void ADragonBoss::StartFlight()
{
	if (!FlightCurve) return;

	if (WingAudioComp && !WingAudioComp->IsPlaying())
	{
		WingAudioComp->Play();
	}
	
	StartZ = GetMesh()->GetRelativeLocation().Z;
	EndZ = StartZ+FlyHeight;
	GetCharacterMovement()->SetMovementMode(MOVE_Flying);
	FlightTimeline->PlayFromStart();
}

bool ADragonBoss::EndFlight(float TargetZ)
{
	if (!FlightCurve || !GetCharacterMovement()->IsFlying()) return false;
	if (WingAudioComp)
	{
		WingAudioComp->Stop();
	}
	StartZ = GetMesh()->GetRelativeLocation().Z;
	EndZ = TargetZ + MeshOffsetZ;
	bIsDescending = true;
	UE_LOG(LogTemp, Warning, TEXT("EndFlight to TargetZ: %f"), TargetZ);
	FlightTimeline->PlayFromStart();
	return true;
}

float ADragonBoss::TakeDamage(float DamageAmount, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	if (OnHealthChanged.IsBound())
	{
		OnHealthChanged.Broadcast(CurrentLife, MaxLife);
	}

	return ActualDamage;
}

EDragonAttack ADragonBoss::ChooseBestAttack(AActor* TargetActor)
{
	
	float DistToPlayer = GetDistanceTo(TargetActor);
	UE_LOG(LogTemp, Display, TEXT("DistToPlayer: %f"), DistToPlayer);
	TArray<EDragonAttack> PossibleAttacks;
	
	for (UDA_DragonAttack* Info : AttackLibrary)
	{
		EDragonAttack Type = Info->AttackType;
		
		float TimeSinceLast = GetWorld()->GetTimeSeconds() - Info->LastTimeUsed;
		if (TimeSinceLast < Info->Cooldown) continue;
		
		if (DistToPlayer < Info->MinRange || DistToPlayer > Info->MaxRange) continue;

		PossibleAttacks.Add(Type);
	}
	
	if (PossibleAttacks.Num() > 0)
	{
		int32 Index = FMath::RandRange(0, PossibleAttacks.Num() - 1);
		return PossibleAttacks[Index];
	}

	return EDragonAttack::None;
}

void ADragonBoss::LauchAttack(UDA_DragonAttack* AttackInfo)
{
	PlayAttack(AttackInfo->Montage);
}

bool ADragonBoss::AttemptTurnToFace(AActor* TargetActor)
{
	if (!TargetActor) return false;
	
	FVector ToTarget = TargetActor->GetActorLocation() - GetActorLocation();
	ToTarget.Z = 0.0f;
	ToTarget.Normalize();
	
	float ForwardDot = FVector::DotProduct(GetActorForwardVector(), ToTarget);
	float AngleDegrees = FMath::RadiansToDegrees(FMath::Acos(ForwardDot));
	
	if (AngleDegrees < MinAngleToTurn)
	{
		return false; 
	}
	
	FVector CrossP = FVector::CrossProduct(GetActorForwardVector(), ToTarget);
    
	UAnimMontage* SelectedMontage = nullptr;

	if (CrossP.Z > 0.0f)
	{
		SelectedMontage = TurnRightMontage;
	}
	else
	{
		SelectedMontage = TurnLeftMontage;
	}

	if (!SelectedMontage) return false;

	FRotator TargetRot = ToTarget.Rotation(); 
	TargetRot.Pitch = 0.0f;
	FVector TargetLoc = GetActorLocation(); 

	MotionWarpingComp->AddOrUpdateWarpTargetFromLocationAndRotation(
		WarpTargetName,
		TargetLoc, 
		TargetRot
	);

	
	PlayAnimMontage(SelectedMontage);
	
	UAnimInstance* AnimInst = GetMesh()->GetAnimInstance();
	if (AnimInst)
	{
		FOnMontageEnded EndDel;
		EndDel.BindUObject(this, &ADragonBoss::OnTurnMontageEnded);
		AnimInst->Montage_SetEndDelegate(EndDel, SelectedMontage);
	}

	return true;
}

void ADragonBoss::Die()
{
	UE_LOG(LogTemp, Warning, TEXT("LE BOSS EST MORT"));

	if (FlightTimeline)
	{
		FlightTimeline->Stop();
	}

	if (BossWidgetInstance)
	{
		BossWidgetInstance->RemoveFromParent();
		BossWidgetInstance = nullptr;
	}

	AAIController* AICon = Cast<AAIController>(GetController());
	if (AICon)
	{
		AICon->BrainComponent->StopLogic("Dragon is Dead");
		AICon->StopMovement();
	}

	if (!bIsDead) 
	{
		if (DeathSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation());
		}
	}

	bIsDead = true;
	if (GetCharacterMovement()->IsFlying())
	{
		if (FlightTimeline)
		{
			StartZ = GetMesh()->GetRelativeLocation().Z;
			EndZ = MeshOffsetZ - GetCapsuleComponent()->GetScaledCapsuleHalfHeight()*2.f;
			//FlightTimeline->SetPlayRate(2.5f);
			FlightTimeline->PlayFromStart();
		}
	}
	else
	{
		PlayAnimMontage(DeathMontage_Ground);
		FinalizeDeath();
	}
    
}

void ADragonBoss::FinalizeDeath()
{
	if (ANavOWGameMode* GM = Cast<ANavOWGameMode>(GetWorld()->GetAuthGameMode()))
	{
		GM->StopAmbientMusic();
	}
	GetCharacterMovement()->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();
	GetMesh()->SetCollisionProfileName("BlockAll");
	GetMesh()->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	if (WingAudioComp)
	{
		WingAudioComp->Stop();
	}
	
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);

	if (PC && VictoryWidgetClass)
	{
		VictoryWidgetInstance = CreateWidget<UUserWidget>(PC, VictoryWidgetClass);

		if (VictoryWidgetInstance)
		{
			VictoryWidgetInstance->AddToViewport();

			FInputModeUIOnly InputMode;
			InputMode.SetWidgetToFocus(VictoryWidgetInstance->TakeWidget());
			InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);

			PC->SetInputMode(InputMode);
			PC->SetShowMouseCursor(true);

			if (APawn* PlayerPawn = PC->GetPawn())
			{
				PlayerPawn->DisableInput(PC);
			}
		}
	}
}

void ADragonBoss::OnRangeOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor == UGameplayStatics::GetPlayerPawn(this, 0))
	{
		if (BossWidgetClass && !BossWidgetInstance)
		{
			APlayerController* PC = Cast<APlayerController>(UGameplayStatics::GetPlayerController(this, 0));
			if (PC)
			{
				BossWidgetInstance = CreateWidget<UBossHealthWidget>(PC, BossWidgetClass);
                
				if (BossWidgetInstance)
				{
					BossWidgetInstance->AssignBoss(this);
					BossWidgetInstance->UpdateHealth(CurrentLife, MaxLife);
                    
					BossWidgetInstance->AddToViewport();
				}
			}
		}
	}
}

void ADragonBoss::OnRangeOverlapEnd(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor == UGameplayStatics::GetPlayerPawn(this, 0))
	{
		if (BossWidgetInstance)
		{
			BossWidgetInstance->RemoveFromParent();
			BossWidgetInstance = nullptr;
		}
	}
}

void ADragonBoss::PlayAttack(UAnimMontage* AttackMontage)
{
	if (!AttackMontage)
	{
		OnAttackFinished.Broadcast();
		return;
	}
	
	PlayAnimMontage(AttackMontage);
	
	if (UAnimInstance* AnimInstance = GetMesh()->GetAnimInstance())
	{
		FOnMontageEnded EndDelegate;
		EndDelegate.BindUObject(this, &ADragonBoss::OnMontageEnded);
		AnimInstance->Montage_SetEndDelegate(EndDelegate, AttackMontage);
	}
}

void ADragonBoss::OnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	OnAttackFinished.Broadcast();
}

void ADragonBoss::OnJawOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
									UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
									bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
		if (OtherActor == PlayerPawn)
		{
			UGameplayStatics::ApplyDamage(OtherActor, 25.0f, GetController(), this, UDamageType::StaticClass());
		}
	}
}

void ADragonBoss::OnTurnMontageEnded(UAnimMontage* Montage, bool bInterrupted)
{
	if (OnTurnFinished.IsBound())
	{
		OnTurnFinished.Broadcast();
	}
}

void ADragonBoss::SetJawCollisionActive(bool bActive)
{
	if (bActive && BiteSound)
	{
		UGameplayStatics::SpawnSoundAttached(BiteSound, GetMesh(), FName("MOUNTAIN_DRAGON_-Head"));
	}
	
	if (JawCollisionBox)
	{
		JawCollisionBox->SetCollisionEnabled(bActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	}
}

void ADragonBoss::SetClawCollisionActive(bool bActive, bool bIsLeft)
{
	// On choisit quelle boite activer selon le booléen bIsLeft
	UBoxComponent* TargetBox = bIsLeft ? LeftClawCollisionBox : RightClawCollisionBox;



	if (bActive && ClawSound)
	{
		FName SocketName = bIsLeft ? FName("MOUNTAIN_DRAGON_-L-Hand") : FName("MOUNTAIN_DRAGON_-R-Hand");
		UGameplayStatics::SpawnSoundAttached(ClawSound, GetMesh(), SocketName);
	}
    
	if (TargetBox)
	{
		TargetBox->SetCollisionEnabled(bActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	}
}

void ADragonBoss::SetFireBreathActive(bool bActive)
{

	if (FireAudioComp)
	{
		if (bActive)
		{
			FireAudioComp->Play();
		}
		else
		{
			FireAudioComp->Stop(); // Ou FadeOut pour plus de douceur
		}
	}
	
	if (FireBreathCone)
	{
		FireBreathCone->SetCollisionEnabled(bActive ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	}

	if (FireParticleComp)
	{
		if (bActive)
		{
			FireParticleComp->Activate(true);
		}
		else
		{
			FireParticleComp->Deactivate();
		}
	}
}

void ADragonBoss::OnFireBreathOverlap(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
									  UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
									  bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
		if (OtherActor == PlayerPawn)
		{
			// Dégâts de feu (peut-être plus élevés ou différents des attaques physiques)
			UGameplayStatics::ApplyDamage(OtherActor, 40.0f, GetController(), this, UDamageType::StaticClass());
		}
	}
}

void ADragonBoss::OnClawOverlapBegin(UPrimitiveComponent* OverlappedComp, AActor* OtherActor, 
									 UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, 
									 bool bFromSweep, const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
		if (OtherActor == PlayerPawn)
		{
			// Tu peux changer les dégâts ici (ex: 15.0f pour un coup de griffe)
			UGameplayStatics::ApplyDamage(OtherActor, 15.0f, GetController(), this, UDamageType::StaticClass());
		}
	}
}