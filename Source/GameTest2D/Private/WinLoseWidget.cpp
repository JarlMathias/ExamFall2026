/** @file WinLoseWidget.cpp
 * @brief Implementation of UWinLoseWidget. */
#include "WinLoseWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


/** @brief Binds the restart and quit buttons. */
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


/** @brief Shows the win or lose text. */
void UWinLoseWidget::SetResult(bool bWon)
{
	if (ResultText)
	{
		// The same screen class is used for both outcomes.
		ResultText->SetText(bWon ? FText::FromString("You Win!") : FText::FromString("You Lose!"));
	}
}

/** @brief Restarts the level by reopening it. */
void UWinLoseWidget::OnRestartButtonClicked()
{
	// Reload the current map to start the level again.
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
	

}


/** @brief Exits the game. */
void UWinLoseWidget::OnQuitButtonClicked()
{
	// Exit the application using the owning player controller.
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
