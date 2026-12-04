/** @file Restock.h
 * @brief Actor that periodically restocks every port's inventory and re-rolls its sell multipliers. */

#pragma once
#include "Item.h"
#include "Restock.generated.h"

class AC_PortBase;
class UInventory;
struct FItem;

/** @brief Restocks port inventories on a repeating timer.
 *
 * On BeginPlay it records each port's starting inventory. Every RestockInterval seconds, any item whose
 * amount has dropped below its original amount is topped up to a random amount within +/-4 of the
 * original, and each port's sell multipliers are re-rolled. */
UCLASS()
class GAMETEST2D_API ARestock : public APawn
{
	GENERATED_BODY()

public:
	/** @brief Collects all ports, saves their original inventories and starts the restock timer. */
	virtual void BeginPlay() override;

	/** Ports being restocked (index matches OriginalInventories). */
	TArray<TWeakObjectPtr<AC_PortBase>> Ports;

	/** Copy of each port's inventory at BeginPlay, used as the restock baseline. */
	TArray<TArray<FItem>> OriginalInventories;

	/** Seconds between restocks. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Restock")
	float RestockInterval = 210.0f;

	/** Handle for the repeating restock timer. */
	FTimerHandle InventoryTimerHandle;

	/** @brief Restocks depleted items in every port and re-rolls their sell multipliers (1.0-2.0, one decimal).
	 *
	 * An item is only restocked if its current amount is below the original; the new amount is random in
	 * [max(0, original - 4), original + 4] and is only applied if it is higher than the current amount. */
	void UpdateInventories();
};
