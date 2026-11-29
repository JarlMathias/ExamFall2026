#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WinLoseWidget.generated.h"

class UTextBlock;
class UButton;



// Result screen that presents the outcome and offers restart or quit actions.
UCLASS()
class GAMETEST2D_API UWinLoseWidget : public UUserWidget
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintCallable, Category = "WinLose")
	void SetResult(bool bWin);
	
	
protected:
	// Binds the Blueprint buttons once the widget is constructed.
	virtual void NativeConstruct() override;
	
	UPROPERTY(meta = (BindWidget))	
	UTextBlock* ResultText;
	UPROPERTY(meta = (BindWidget))	
	UButton* RestartButton;
	UPROPERTY(meta = (BindWidget))
	UButton* QuitButton;
	
	UFUNCTION()
	void OnRestartButtonClicked();
	UFUNCTION()
	void OnQuitButtonClicked();
	
};
