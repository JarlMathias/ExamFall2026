/** @file BoatWidget.h
 * @brief Boat cargo widget that lists the boat inventory for selling. */
#pragma once
#include "Blueprint/UserWidget.h"
#include "BoatWidget.generated.h"

struct FItem;
class UBoatItemWidget;
class UScrollBox;
class UTextBlock;
class UButton;
class Aboat_blueprint;

/** @brief Boat cargo window: lists a boat's inventory so the player can sell items.
 *
 * Each item is shown as a UBoatItemWidget in InventoryContainer. The list refreshes automatically
 * when the boat's UInventory broadcasts OnInventoryChanged.
 */
UCLASS()
class GAMETEST2D_API UBoatWidget : public UUserWidget
{
	GENERATED_BODY()
protected:
	/** @brief Binds the close button, sets the title, subscribes to the boat inventory and fills the list.
	 * @note Boat must be set (SetBoat) before the widget is constructed.
	 */
	virtual void NativeConstruct() override;
	/** @brief Unsubscribes from the boat inventory and removes the path overlay from the map. */
	virtual void NativeDestruct() override;
	
	/** @brief Clears InventoryContainer and adds one item slot per item in the boat inventory. */
	UFUNCTION()
	void RefreshInventory();
	
	/** The boat whose inventory is displayed. Set with SetBoat(). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Widget")
	TObjectPtr<Aboat_blueprint> Boat = nullptr;
	
	/** Boat name shown in WidgetTitle. Set with SetBoatName() before construction. */
	FString BoatName;
	
	/** Title text; shows BoatName. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WidgetTitle;
	
	/** Button that closes the widget. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	/** Scroll box that holds the item slot widgets. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> InventoryContainer;
	
	/** Widget class created for each item slot. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UBoatItemWidget> BoatItemWidgetClass;
	
	/** @brief Removes the widget from its parent. */
	UFUNCTION()
	void OnCloseClicked();
	
	/** @brief Creates a UBoatItemWidget for an item and adds it to InventoryContainer.
	 * @param Item The item (and amount) to display.
	 */
	void AddInventorySlot(FItem Item);
	
public:
	/** @brief Sets the boat whose inventory this widget shows. Call before adding to the viewport.
	 * @param InBoat The boat to display.
	 */
	void SetBoat(Aboat_blueprint* InBoat);
	/** @brief Sets the title text shown at the top of the widget. Call before adding to the viewport.
	 * @param InBoatName Name of the boat.
	 */
	void SetBoatName(FString InBoatName);
	/** @brief Public wrapper for RefreshInventory(); rebuilds the item list. */
	void Refresh();
};
