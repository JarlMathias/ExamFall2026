#include "Cpp_PlayerHUDWidget.h"
#include "GameTest2DGameInstance.h"
#include "Components/TextBlock.h"
#include "Components/SpinBox.h"
#include "Components/Button.h"

void UCpp_PlayerHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (SpeedSpinBox)
	{
		SpeedSpinBox->OnValueChanged.AddDynamic(
			this, &UCpp_PlayerHUDWidget::OnSpeedChanged
		);
	}
	
	if (SeedSpinBox)
	{
		UGameTest2DGameInstance* GameInstance = GetGameInstance<UGameTest2DGameInstance>();
		if (GameInstance)
		{
			SeedSpinBox->SetValue(GameInstance->Seed);
		}
		SeedSpinBox->OnValueChanged.AddDynamic(
			this, &UCpp_PlayerHUDWidget::OnSeedChanged
		);
	}
	
	if (StartSimButton)
	{
		StartSimButton->OnClicked.AddDynamic(
			this, &UCpp_PlayerHUDWidget::OnStartSimClicked
		);
	}
}

void UCpp_PlayerHUDWidget::SetGold(int32 NewGold)
{
	if (GoldText)
	{
		GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %d"), NewGold)));
	}
}

void UCpp_PlayerHUDWidget::SetBoatCount(int32 NewBoatCount)
{
	if (BoatCountText)
	{
		BoatCountText->SetText(FText::FromString(FString::Printf(TEXT("Boat Count: %d"), NewBoatCount)));
	}
}

void UCpp_PlayerHUDWidget::SetBoatSpeed(float NewBoatSpeed)
{
	if (BoatSpeedText)
	{
		BoatSpeedText->SetText(FText::FromString(FString::Printf(TEXT("Boat Speed: %.1f"), NewBoatSpeed)));
	}
}

void UCpp_PlayerHUDWidget::SetCargoLimit(int32 NewCargoLimit)
{
	if (CargoLimitText)
	{
		CargoLimitText->SetText(FText::FromString(FString::Printf(TEXT("Cargo Limit: %d"), NewCargoLimit)));
	}
}

void UCpp_PlayerHUDWidget::SetTimer(int32 NewTimer)
{
	if (TimerText)
	{
		int32 Minutes = NewTimer / 60;
		int32 Seconds = NewTimer % 60;

		TimerText->SetText(FText::FromString(
			FString::Printf(TEXT("Timer: %02d:%02d"), Minutes, Seconds)
		));
	}
}

void UCpp_PlayerHUDWidget::OnSpeedChanged(float NewValue)
{
	UGameTest2DGameInstance* GameInstance = GetGameInstance<UGameTest2DGameInstance>();
	if (!GameInstance){return;}
	
	GameInstance->SetDT(static_cast<double>(NewValue));
}

void UCpp_PlayerHUDWidget::OnSeedChanged(float NewValue)
{
	UGameTest2DGameInstance* GameInstance = GetGameInstance<UGameTest2DGameInstance>();
	if (!GameInstance){return;}
	
	GameInstance->Seed = static_cast<int32>(NewValue);
}

void UCpp_PlayerHUDWidget::OnStartSimClicked()
{
	UGameTest2DGameInstance* GameInstance = GetGameInstance<UGameTest2DGameInstance>();
	if (!GameInstance){return;}
	
	GameInstance->bSimPaused = false;
}
