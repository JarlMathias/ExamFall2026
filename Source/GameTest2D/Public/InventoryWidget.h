/** @file InventoryWidget.h
 * @brief Port inventory / trade widget (buy items and travel to the port). */
#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "C_PortBase.h"
#include "InventoryWidget.generated.h"


struct FItem;
class UScrollBox;
class UButton;
class UTextBlock;
class UItemWidget;

/** @brief Port trade window (WBP_Port): lists a port's inventory and lets the player buy items or travel there.
 *
 * Each item is shown as a UItemWidget in InventoryContainer. The list refreshes automatically
 * when the port's UInventory broadcasts OnInventoryChanged. While open, the path from the
 * player's boat to the port is drawn on the map.
 */
UCLASS()
class GAMETEST2D_API UInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	/** @brief Binds the buttons, sets the title, subscribes to the port inventory, fills the list,
	 * and visualizes the path from the current boat to the port.
	 * @note Port must be set (SetPort) before the widget is constructed.
	 */
	virtual void NativeConstruct() override;
	/** @brief Unsubscribes from the port inventory and removes the path overlay from the map. */
	virtual void NativeDestruct() override;
	
	/** @brief Clears InventoryContainer and adds one item slot per item in the port inventory. */
	UFUNCTION()
	void RefreshInventory();

	/** The port whose inventory is displayed. Set with SetPort(). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port / Inventory")
	TObjectPtr<AC_PortBase> Port = nullptr;
	
	/** Scroll box that holds the item slot widgets. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UScrollBox> InventoryContainer;
	
	/** Button that closes the widget. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> CloseButton;
	
	/** Button that sends the current boat to this port without avoiding storms. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TravelButton;
	
	/** Button that sends the current boat to this port along a storm-avoiding path. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NotStormTravelButton;
	
	/** Title text; shows PortName. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WidgetTitle;
	
	/** Widget class created for each item slot. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Inventory")
	TSubclassOf<UItemWidget> ItemWidgetClass;
	
	/** Port name shown in WidgetTitle. Set with SetPortName() before construction. */
	FString PortName;
	
	/** @brief Removes the widget from its parent. */
	UFUNCTION()
	void OnCloseClicked();
	
	/** @brief Creates a UItemWidget for an item and adds it to InventoryContainer.
	 * @param Item The item (and amount) to display.
	 */
	void AddInventorySlot(FItem Item);

public:
	/** @brief Sets the port whose inventory this widget shows. Call before adding to the viewport.
	 * @param InPort The port to display.
	 */
	void SetPort(AC_PortBase* InPort);

	/** @brief Sets the title text shown at the top of the widget. Call before adding to the viewport.
	 * @param InName Name of the port.
	 */
	void SetPortName(FString InName);
	
	/** @brief Moves the current boat to Port without avoiding storms (HandleBoatMove(Port, false)). */
	UFUNCTION(BlueprintCallable)
	void OnTravelClicked();
	
	/** @brief Moves the current boat to Port along a storm-avoiding path (HandleBoatMove(Port, true)). */
	UFUNCTION(BlueprintCallable)
	void OnNotStormTravelClicked();
	
	/** @brief Public wrapper for RefreshInventory(); rebuilds the item list. */
	void Refresh();
};
