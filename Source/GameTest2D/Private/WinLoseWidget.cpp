#include "WinLoseWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


void UWinLoseWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	// Bind each optional Blueprint button to its corresponding action.
	if (RestartButton)
	{
		RestartButton->
		OnClicked.AddDynamic(
			this,
			&UWinLoseWidget::OnRestartButtonClicked);
	}
	
	if (QuitButton)
	{
		QuitButton->
		OnClicked.AddDynamic(this,
			&UWinLoseWidget::OnQuitButtonClicked);
	}
}


void UWinLoseWidget::SetResult(bool bWon)
{
	if (ResultText)
	{
		// The same screen class is used for both outcomes.
		ResultText->SetText(bWon ? FText::FromString("You Win!") : FText::FromString("You Lose!"));
	}
}

void UWinLoseWidget::OnRestartButtonClicked()
{
	// Reload the current map to start the level again.
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
	

}


void UWinLoseWidget::OnQuitButtonClicked()
{
	// Exit the application using the owning player controller.
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
