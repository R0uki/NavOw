#include "NavOWGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "Components/AudioComponent.h"

ANavOWGameMode::ANavOWGameMode()
{
	// stub
}

void ANavOWGameMode::StartAmbientMusic()
{
	if (MusicAudioComp && MusicAudioComp->IsPlaying()) return;

	if (BackgroundMusic)
	{
		MusicAudioComp = UGameplayStatics::SpawnSound2D(this, BackgroundMusic);
	}
}

void ANavOWGameMode::StopAmbientMusic()
{
	if (MusicAudioComp)
	{
		MusicAudioComp->FadeOut(2.0f, 0.0f);
	}
}