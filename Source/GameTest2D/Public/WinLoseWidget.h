/** @file WinLoseWidget.h
 * @brief End-of-game result screen with restart and quit buttons. */
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WinLoseWidget.generated.h"

class UTextBlock;
class UButton;



/** @brief Result screen that presents the outcome and offers restart or quit actions. */
UCLASS()
class GAMETEST2D_API UWinLoseWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	/** @brief Sets the result text to "You Win!" or "You Lose!".
	 * @param bWin True if the player won. */
	UFUNCTION(BlueprintCallable, Category = "WinLose")
	void SetResult(bool bWin);
	
	
protected:
	/** @brief Binds the Blueprint buttons once the widget is constructed. */
	virtual void NativeConstruct() override;
	
	/** Text showing the game result. */
	UPROPERTY(meta = (BindWidget))	
	UTextBlock* ResultText;
	/** Button that restarts the current level. */
	UPROPERTY(meta = (BindWidget))	
	UButton* RestartButton;
	/** Button that quits the game. */
	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton;
	
	/** @brief Reloads the current level. */
	UFUNCTION()
	void OnRestartButtonClicked();
	/** @brief Quits the application. */
	UFUNCTION()
	void OnQuitButtonClicked();
	
};
