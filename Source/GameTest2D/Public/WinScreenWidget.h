#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WinScreenWidget.generated.h"

class UButton;

// Base class for the win screen. Make a WBP that inherits from this and add two
// buttons named exactly "RestartButton" and "ExitButton".
UCLASS()
class GAMETEST2D_API UWinScreenWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	virtual void NativeConstruct() override;

protected:
	UPROPERTY(meta = (BindWidget), VisibleAnywhere, BlueprintReadOnly, Category = "WinScreen")
	UButton* RestartButton;

	UPROPERTY(meta = (BindWidget), VisibleAnywhere, BlueprintReadOnly, Category = "WinScreen")
	UButton* ExitButton;

	UFUNCTION(BlueprintCallable, Category = "WinScreen")
	void OnRestartClicked();

	UFUNCTION(BlueprintCallable, Category = "WinScreen")
	void OnExitClicked();
};
