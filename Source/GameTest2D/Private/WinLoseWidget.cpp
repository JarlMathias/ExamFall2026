#include "WinLoseWidget.h"
#include "Components/TextBlock.h"
#include "Components/Button.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"


void UWinLoseWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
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
		ResultText->SetText(bWon ? FText::FromString("You Win!") : FText::FromString("You Lose!"));
	}
}

void UWinLoseWidget::OnRestartButtonClicked()
{
	UGameplayStatics::OpenLevel(this, FName(*UGameplayStatics::GetCurrentLevelName(this)));
	

}


void UWinLoseWidget::OnQuitButtonClicked()
{
	UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
}
