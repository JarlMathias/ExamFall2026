/** @file Monument_Widget.h
 * @brief Price prompt widget shown when the player clicks the monument. */
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Monument_Widget.generated.h"

class UButton;
class UTextBlock;

/** @brief Parameterless delegate used for the monument prompt's events. */
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FMonumentPurchaseConfirmed);

/** @brief Displays the monument cost and reports the player's choice to the owning actor. */
UCLASS()
class GAMETEST2D_API UMonument_Widget : public UUserWidget
{
	GENERATED_BODY()

public:
	/** @brief Updates the displayed cost text.
	 * @param Price Monument price in gold. */
	UFUNCTION(BlueprintCallable, Category = "Monument")
	void SetPrice(int32 Price);

	/** Broadcast when the confirm button is clicked; lets the monument actor handle the purchase logic. */
	UPROPERTY(BlueprintAssignable, Category = "Monument")
	FMonumentPurchaseConfirmed OnPurchaseConfirmed;

	/** Broadcast when the close button is clicked; lets the monument actor close the prompt. */
	UPROPERTY(BlueprintAssignable, Category = "Monument")
	FMonumentPurchaseConfirmed OnCloseRequested;

protected:
	/** @brief Hooks up the buttons after the widget's bound Blueprint controls are ready. */
	virtual void NativeConstruct() override;

	/** Text showing the monument price. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> PriceText;

	/** Button that confirms the purchase. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> ConfirmPurchaseButton;

	/** Button that closes the prompt. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;

private:
	/** @brief Broadcasts OnPurchaseConfirmed (button handlers forward UI actions through the public delegates). */
	UFUNCTION()
	void HandleConfirmPurchaseClicked();

	/** @brief Broadcasts OnCloseRequested. */
	UFUNCTION()
	void HandleCloseClicked();
	
};
