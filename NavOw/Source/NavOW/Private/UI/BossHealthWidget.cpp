#include "UI/BossHealthWidget.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"

void UBossHealthWidget::AssignBoss(ADragonBoss* Boss)
{
	if (Boss)
	{
		Boss->OnHealthChanged.RemoveDynamic(this, &UBossHealthWidget::OnBossHealthChanged);
		Boss->OnHealthChanged.AddDynamic(this, &UBossHealthWidget::OnBossHealthChanged);
	}
}

void UBossHealthWidget::UpdateHealth(int32 CurrentHealth, int32 MaxHealth)
{
	OnBossHealthChanged(CurrentHealth, MaxHealth);
}

void UBossHealthWidget::OnBossHealthChanged(int32 CurrentHealth, int32 MaxHealth)
{
	if (HealthBar && MaxHealth > 0)
	{
		float Percent = (float)CurrentHealth / (float)MaxHealth;
		HealthBar->SetPercent(Percent);
	}

	if (HealthText)
	{
		FText TextInfo = FText::Format(NSLOCTEXT("HUD", "BossHP", "{0} / {1}"), CurrentHealth, MaxHealth);
		HealthText->SetText(TextInfo);
	}
}