/** @file BoatItemWidget.h
 * @brief Item row widget used in the boat cargo window for selling items. */
#pragma once
#include "Item.h"
#include "Blueprint/UserWidget.h"
#include "BoatItemWidget.generated.h"

class UBoatWidget;
class Aboat_blueprint;
class AC_PortBase;
class UButton;
class UTextBlock;

/** @brief One row in the boat cargo window (UBoatWidget) showing an item the player can sell.
 *
 * Displays name, description, amount and sell price. The price is the item's BaseSellValue
 * scaled by the selected port's (Boat->CurrentPortForPath) per-item multiplier.
 */
UCLASS()
class GAMETEST2D_API UBoatItemWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	/** @brief Calculates the sell price and fills the text fields, then binds the sell button.
	 * @note If the boat has no CurrentPortForPath it shows a debug message and returns early,
	 *       leaving the texts empty and the sell button unbound.
	 */
	virtual void NativeConstruct() override;
	
	/** The item (and the boat's amount of it) this row represents. */
	UPROPERTY()
	FItem Item;
	
	/** Shows the sell price at the selected port. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextPrice;
	
	/** Shows the item name. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextName;
	
	/** Shows the item description. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextDescription;
	
	/** Shows how many of the item the boat carries. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TextAmount;
	
	/** Sells one of the item when clicked. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SellButton;
	
	/** @brief Sells one unit of the item: adds ItemPrice gold and removes it from the boat inventory.
	 *
	 * Only works if the boat is the active boat, is docked (atDestination) at the selected port
	 * (CurrentPort == CurrentPortForPath), and that port is a trading port (AC_PortBase but not an
	 * ACpp_ResourcePointChild).
	 */
	UFUNCTION()
	void OnSellButtonClicked();
	
	/** The boat that owns the item. Set with SetBoat(). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "References")
	TObjectPtr<Aboat_blueprint> Boat = nullptr;
	
	/** Sell price for one unit, calculated in NativeConstruct(). */
	UPROPERTY()
	float ItemPrice;
	
public:
	/** @brief Sets the item to display. Call before adding the widget to a parent.
	 * @param InItem The item to show.
	 */
	void SetItem(FItem InItem);
	/** @brief Sets the boat that owns the item. Call before adding the widget to a parent.
	 * @param InBoat The boat.
	 */
	void SetBoat(Aboat_blueprint* InBoat);
};
