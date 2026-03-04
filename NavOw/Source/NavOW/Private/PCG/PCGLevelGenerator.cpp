
#include "PCG/PCGLevelGenerator.h"
#include "NavOWGameInstance.h"
#include "NavOWGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerController.h"
#include "PCGGraph.h"
#include "PCGSubsystem.h"
#include "PCGComponent.h"

APCGLevelGenerator::APCGLevelGenerator()
{
	PrimaryActorTick.bCanEverTick = true; 
	PrimaryActorTick.bStartWithTickEnabled = true;
}



void APCGLevelGenerator::BeginPlay()
{
	Super::BeginPlay();

	// 1. Setup UI (Comme avant)
	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	if (LoadingWidgetClass && PC)
	{
		LoadingWidgetInstance = CreateWidget<UUserWidget>(PC, LoadingWidgetClass);
		if (LoadingWidgetInstance)
		{
			LoadingWidgetInstance->AddToViewport(9999);
			FInputModeUIOnly InputMode;
			PC->SetInputMode(InputMode);
			PC->SetShowMouseCursor(true);
		}
	}

	// 2. Setup PCG
	if (TargetPCGActor)
	{
		TargetComponent = TargetPCGActor->FindComponentByClass<UPCGComponent>();
        
		// CORRECTION : On attend la frame suivante pour toucher au sous-système PCG
		if (TargetComponent)
		{
			GetWorld()->GetTimerManager().SetTimerForNextTick(this, &APCGLevelGenerator::ApplySeedAndGenerate);
		}
	}
}

void APCGLevelGenerator::ApplySeedAndGenerate()
{
	if (!TargetComponent || !GetWorld()) return;

	if (UNavOWGameInstance* GI = Cast<UNavOWGameInstance>(GetGameInstance()))
	{
		if (GI->WorldSeed != -1)
		{
			// 1. Appliquer la Seed sur le composant (Template)
			TargetComponent->Seed = GI->WorldSeed;

			// 2. Appliquer la Seed sur l'Instance de Graph (si paramètres utilisés)
			if (!TargetComponent->GetGraphInstance()) 
			{
				TargetComponent->SetGraph(TargetComponent->GetGraph());
			}
			if (UPCGGraphInstance* GraphInst = TargetComponent->GetGraphInstance())
			{
				GraphInst->SetGraphParameter(FName("UserSeed"), GI->WorldSeed);
			}

			// 3. LA CORRECTION : Ne pas utiliser RefreshRuntimeGenComponent
			if (UPCGSubsystem* PCGSubsystem = UPCGSubsystem::GetInstance(GetWorld()))
			{
				// A. On détruit manuellement les partitions existantes
				// Cela force le vide, sans essayer de recréer des fichiers d'acteurs illégaux
				PCGSubsystem->CleanupLocalComponentsImmediate(TargetComponent, true);

				// B. On réactive simplement la génération
				// Le "Runtime Scheduler" du PCG détectera le manque de partitions et les recréera proprement
				TargetComponent->Generate(true);
                
				UE_LOG(LogTemp, Warning, TEXT("Génération Runtime relancée (Nettoyage + Generate) avec Seed : %d"), GI->WorldSeed);
			}
		}
	}
}

void APCGLevelGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

    // Sécurité : Si pas de widget ou pas de composant, on arrête
    if (!LoadingWidgetInstance || !TargetComponent) return;

    // 1. On suppose que c'est fini par défaut
    bool bIsEverythingDone = true;

    // 2. On vérifie d'abord le composant principal (au cas où)
    if (TargetComponent->IsGenerating())
    {
        bIsEverythingDone = false;
    }
    else
    {
        // 3. LA CLEF : On vérifie tous les "ouvriers" (Local Components) via le sous-système
        if (UPCGSubsystem* PCGSubsystem = UPCGSubsystem::GetInstance(GetWorld()))
        {
            // Cette fonction boucle sur tous les acteurs de partition créés par notre composant
            PCGSubsystem->ForAllRegisteredLocalComponents(TargetComponent, [&](UPCGComponent* LocalComp)
            {
                if (LocalComp && LocalComp->IsGenerating())
                {
                    bIsEverythingDone = false; // Un ouvrier travaille encore !
                }
            });
        }
    }

    // 4. Petite sécurité temporelle (Optionnel mais recommandé)
    // Parfois, entre le "Cleanup" et le début du "Generate", il y a une micro-frame où rien ne se passe.
    // On peut ajouter un timer simple (ex: float TimeWaited) pour ne pas débloquer instantanément.
    static float TimeWaited = 0.0f;
    TimeWaited += DeltaTime;
    if (TimeWaited < 1.0f) bIsEverythingDone = false; // Force au moins 1 seconde d'attente

    // 5. Si tout est vraiment fini
    if (bIsEverythingDone)
    {
    	OnGenerationComplete(TargetComponent);
        
        UE_LOG(LogTemp, Warning, TEXT("Génération COMPLÈTE (Partitions incluses) !"));
        SetActorTickEnabled(false);
    }
}

void APCGLevelGenerator::OnGenerationComplete(UPCGComponent* Component)
{
	if (ANavOWGameMode* GM = Cast<ANavOWGameMode>(UGameplayStatics::GetGameMode(this)))
	{
		GM->StartAmbientMusic();
	}

	// Nettoyage UI + Rendre les contrôles
	if (LoadingWidgetInstance)
	{
		LoadingWidgetInstance->RemoveFromParent();
		LoadingWidgetInstance = nullptr;
	}

	if (APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0))
	{
		FInputModeGameOnly InputMode;
		PC->SetInputMode(InputMode);
		PC->SetShowMouseCursor(false);
	}
}

void APCGLevelGenerator::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
    
	Super::EndPlay(EndPlayReason);
}