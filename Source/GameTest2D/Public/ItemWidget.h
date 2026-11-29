/** @file ItemWidget.h
 * @brief Item row widget used in the port trade window for buying items. */
#pragma once

#include "CoreMinimal.h"
#include "Item.h"
#include "Blueprint/UserWidget.h"
#include "C_PortBase.h"
#include "ItemWidget.generated.h"

class Aboat_blueprint;
class UButton;
class UTextBlock;

/** @brief One row in the port trade window (UInventoryWidget) showing an item the player can buy.
 *
 * Displays name, description, amount and price. The price is the item's CostValue scaled by the
 * port's per-item multiplier, and is shown green if the player can afford it, red otherwise.
 */
UCLASS()
class GAMETEST2D_API UItemWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	/** @brief Calculates the price and fills the text fields, then binds the buy button.
	 * @note Item and Port must be set (SetItem / SetPort) before construction.
	 */
	virtual void NativeConstruct() override;
	
	/** The item (and the port's amount of it) this row represents. */
	UPROPERTY()
	FItem Item;
	
	/** Shows the buy price; green if affordable, red if not. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextPrice;
	
	/** Shows the item name. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextName;
	
	/** Shows the item description. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextDescription;
	
	/** Shows how many of the item the port has. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextAmount;
	
	/** Buys one of the item when clicked. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> BuyButton;
	
	/** @brief Buys one unit of the item and moves it from the port to the current boat.
	 *
	 * Only works if the current boat is docked at this port (CurrentPort == Port and atDestination),
	 * the player has enough gold, and the boat's total item amount is below its inventory MaxSize.
	 */
	UFUNCTION()
	void OnBuyButtonClicked();
	
	/** The port selling the item. Set with SetPort(). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "References")
	TObjectPtr<AC_PortBase> Port = nullptr;
	
	/** The player's active boat (currentBoat == true); looked up when the buy button is clicked. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "References")
	TObjectPtr<Aboat_blueprint> CurrentBoat;
	
	/** Buy price for one unit, calculated in NativeConstruct(). */
	UPROPERTY()
	int32 ItemPrice;
	
public:
	/** @brief Sets the item to display. Call before adding the widget to a parent.
	 * @param InItem The item to show.
	 */
	void SetItem(FItem InItem);
	
	/** @brief Sets the port selling the item. Call before adding the widget to a parent.
	 * @param InPort The port.
	 */
	void SetPort(AC_PortBase* InPort);
};
