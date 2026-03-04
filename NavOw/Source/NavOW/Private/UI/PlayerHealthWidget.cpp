#include "UI/PlayerHealthWidget.h"
#include "Components/ProgressBar.h"

void UPlayerHealthWidget::UpdateHealth(int32 CurrentHealth, int32 MaxHealth)
{
	if (HealthBar && MaxHealth > 0)
	{
		float Percent = static_cast<float>(CurrentHealth) / static_cast<float>(MaxHealth);
		HealthBar->SetPercent(Percent);
	}
}