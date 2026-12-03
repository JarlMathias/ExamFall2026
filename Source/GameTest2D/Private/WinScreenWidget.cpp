#include "WinScreenWidget.h"

#include "GameTest2DGameInstance.h"
#include "Components/Button.h"
#include "Kismet/KismetSystemLibrary.h"

void UWinScreenWidget::NativeConstruct()
{
	Super::NativeConstruct();

	if (RestartButton)
	{
		RestartButton->OnClicked.AddUniqueDynamic(this, &UWinScreenWidget::OnRestartClicked);
	}
	if (ExitButton)
	{
		ExitButton->OnClicked.AddUniqueDynamic(this, &UWinScreenWidget::OnExitClicked);
	}
}

void UWinScreenWidget::OnRestartClicked()
{
	if (UGameTest2DGameInstance* GameInstance = GetGameInstance<UGameTest2DGameInstance>())
	{
		GameInstance->RestartGame();
	}
}

void UWinScreenWidget::OnExitClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
