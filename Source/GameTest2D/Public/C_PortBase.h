/** @file C_PortBase.h
 * @brief Base port actor with a clickable area, a trade inventory and per-resource sell multipliers. */

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "Item.h"
#include "ItemDataAsset.h"
#include "C_PortBase.generated.h"

// Forward declarations, the full headers are included in the .cpp to keep compile times down
class UInventoryWidget;
class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class UUserWidget;
class UInventory;

/** @brief How an inventory is sorted before it is shown in a widget (exposed to Blueprint). */
UENUM(BlueprintType)
enum class EItemSortType : uint8
{
	CostValue,     ///< Sort by the item's buy cost.
	BaseSellValue, ///< Sort by the item's base sell value.
	Amount         ///< Sort by the stack amount.
};

/** @brief Base class for every port on the map.
 *
 * Clicking the port opens its inventory widget (closing any other open port widget), and each port
 * has its own inventory of items to trade. */
UCLASS()
class GAMETEST2D_API AC_PortBase : public AActor
{
	GENERATED_BODY()


public:
	/** @brief Creates the root, click box, mesh and inventory components. Ports do not tick. */
	AC_PortBase();

	/** The port widget that is open right now (shared by all ports, so only one can be open at a time).
	 * Static, so ACPP_ClickAbleMapArea can also close it when the map is clicked. */
	static TWeakObjectPtr<UUserWidget> CurrentlyOpenWidget;
	
	UFUNCTION(BlueprintCallable, Category = "UI")
	static UUserWidget* GetCurrentlyOpenWidget();

	/** Display name of the port, shown in its widget. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PortName;

	/** Items the port has for trade (max size 100). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventory> Inventory = nullptr;

	/** Multiplier applied to the sell price of driftwood at this port (randomized by ARestock). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	float DriftwoodSellMultiplier = 1.0f;

	/** Multiplier applied to the sell price of tuna at this port (randomized by ARestock). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	float TunaSellMultiplier = 1.0f;

	/** Multiplier applied to the sell price of pearls at this port (randomized by ARestock). */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	float PearlSellMultiplier = 1.0f;

	/** @brief Gets the price of buying an item from this port.
	 * @param Item The item to price.
	 * @return The item's CostValue, or 0 if it has no item data. */
	virtual int32 GetItemPrice(const FItem& Item) const
	{
		return Item.ItemData ? Item.ItemData->CostValue : 0;
	}

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Port")
	int PortID;
	
protected:
	/** @brief Binds OnBoxClicked to the click box. */
	virtual void BeginPlay() override;

	/** Root scene component. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	USceneComponent* RootComp;

	/** Invisible box that receives the mouse clicks (attached to RootComp). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;

	/** The visual of the port, has no collision so it doesn't block the clicks. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UStaticMeshComponent* PortMesh;

	/** Which widget to open when the port is clicked (set to WBP_Port in the Blueprint). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UInventoryWidget> Widgetclass;

	/** The widget this port created last time it was clicked.
	 * Transient = not saved with the level, it only exists while playing. */
	UPROPERTY(Transient)
	TObjectPtr<UInventoryWidget> WidgetInstance = nullptr;

	/** How the inventory is sorted when the port widget is opened. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	EItemSortType SortType = EItemSortType::Amount;

	/** @brief Opens this port's inventory widget when BoxCollision is clicked (bound in BeginPlay).
	 *
	 * Sorts the inventory, closes any other open port widget, shows this port's widget and refreshes all widgets.
	 * Must be a UFUNCTION so AddDynamic can bind to it.
	 * @param TouchedComponent The component that was clicked.
	 * @param ButtonPressed The mouse button used. */
	UFUNCTION()
	virtual void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);
	
	UFUNCTION(BlueprintCallable)
	virtual void OnHotKeyClicked();
};
