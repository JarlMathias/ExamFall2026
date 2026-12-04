// Fill out your copyright notice in the Description page of Project Settings.

/** @file boat_blueprint.h
 * @brief Player-controlled boat pawn that pathfinds between ports, carries an inventory and reacts to hazards. */

#pragma once

#include "CoreMinimal.h"
#include "Maps.h"
#include "GameFramework/Pawn.h"
#include "vector"
#include "C_PortBase.h"
#include "MapTiles.h"
#include "TimerManager.h"
#include "Components/BoxComponent.h"
#include "boat_blueprint.generated.h"

class UBoatWidget;
class UInventory;

/** @brief A boat pawn that the player selects and sends between ports.
 *
 * Clicking the boat selects it, highlights it and opens its UBoatWidget. When ordered to a port
 * (via HandleBoatMove) the boat runs A* over the global tile map and moves tile by tile using
 * latent MoveComponentTo calls, where each step's duration scales with the tile cost and boatSpeed.
 * Entering a storm tile halves the cargo in its inventory. */
UCLASS()
class GAMETEST2D_API Aboat_blueprint : public APawn
{
	GENERATED_BODY()

public:
	/** @brief Creates the root, box collision (click target), mesh and inventory components. */
	Aboat_blueprint();


protected:
	/** @brief Binds the click handler on the box collision and clears any path visuals. */
	virtual void BeginPlay() override;

	/** Timer handle reserved for triggering movement (currently unused; movement is driven by latent actions). */
	FTimerHandle BoatMoveTimer;

	/** @brief Moves the boat one tile along inDirections and schedules itself to run again when the move finishes.
	 *
	 * Checks the current tile for hazards, updates rotation and path visuals, and sets atDestination
	 * (clearing the travel path visuals) once the last tile is reached. */
	UFUNCTION(BlueprintCallable)
	void boatMove();

public:
	/** True if this is the currently selected boat. Only one boat is selected at a time. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Set in editor")
	bool currentBoat = false;

	/** Display name of the boat, shown in its widget. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boat")
	FString boatName;

	/** Cargo carried by the boat. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventory> Inventory = nullptr;

	/** @brief Gets the value the boat receives when selling an item.
	 * @param Item The item to evaluate.
	 * @return The item's BaseSellValue, or 0 if it has no item data. */
	virtual int32 GetSellValue(const FItem& Item) const
	{
		return Item.ItemData ? Item.ItemData->BaseSellValue : 0;
	}

	/** Port the boat is currently travelling to (set by HandleBoatMove). */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	TObjectPtr<AC_PortBase> CurrentPort = nullptr;

	/** Port currently selected for this boat in the UI. Used to preview the path when the boat is clicked and for sell price multipliers. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
    TObjectPtr<AC_PortBase> CurrentPortForPath = nullptr;

	/** True once the boat has finished moving along its path. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	bool atDestination = false;

	/** @brief Called every frame.
	 * @param DeltaTime Seconds since the last frame. */
	virtual void Tick(float DeltaTime) override;

	/** Root scene component. */
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;

	/** Visual mesh of the boat (no collision). */
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* MeshComp;

	/** Overlay material applied to the mesh while the boat is selected. */
	UPROPERTY(EditAnywhere, Category="Components")
	UMaterialInterface* OverlayMaterial;

	/** Collision box that receives mouse clicks to select the boat. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;

	/** @brief Selects this boat when clicked.
	 *
	 * Sorts the inventory by SortType, replaces any open boat widget with this boat's widget,
	 * deselects all other boats, highlights this one and previews the path to CurrentPortForPath.
	 * @param TouchedComponent The component that was clicked.
	 * @param ButtonPressed The mouse button used. */
	UFUNCTION()
	void onBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);	
	
	
	//Same function as onBoxClicked but to be called by a button input set in blueprint
	UFUNCTION(BlueprintCallable)
	void onHotKeyClicked();
	
	/** Path returned by A*: ordered (x, y) tile coordinates on the map, consumed by boatMove. */
	std::vector<std::pair<int, int>> inDirections;

	/** @brief Computes an A* path from the boat's current tile to the goal and starts moving.
	 *
	 * Does nothing if the boat's start tile is impassable (-1).
	 * @param iteration Path index to start moving from (1 skips the start tile).
	 * @param inGrid Cost grid to pathfind over.
	 * @param xGoal Goal X in world units (converted to a tile by dividing by 100).
	 * @param yGoal Goal Y in world units (converted to a tile by dividing by 100). */
	void boatDirections(int iteration, const std::vector<std::vector<int>>& inGrid, int xGoal, int yGoal);

	/** @brief Applies hazard effects for the tile the boat just reached.
	 *
	 * On a storm tile (type 6) all inventory items are halved and the boat becomes immune for the next 4 moves. */
	void CheckTileBoatOn();

	/** @brief Handler bound to the BoatMoveEvent dispatcher; sends the boat to a port.
	 * @param port Destination port.
	 * @param bAvoidStorm If true, pathfinds on the storm-free map instead of the regular map. */
	UFUNCTION()
	void HandleBoatMove(AC_PortBase* port, bool bAvoidStorm);

	/** @brief Sets ToTurnRot to face from the current path tile towards the next one. */
	void SetBoatRotation();

	/** Target rotation used for the next MoveComponentTo step. */
	FRotator ToTurnRot = {0, 0, 0};

	/** Index of the next tile in inDirections to move to. */
	int CurrentDirectionIndex = 0;

	/** Remaining moves during which storm damage is skipped, so a storm only hits once. */
	int stormOnlyHitOnce = 0;

	/** Time multiplier per tile used in MoveComponentTo ("SMALLER IS FASTER"). May be used by the skill tree. */
	UPROPERTY(EditAnywhere)
	float boatSpeed = 1.0f;

	/** @brief Called to bind functionality to input.
	 * @param PlayerInputComponent The input component to bind to. */
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	/** How the inventory is sorted when the boat widget is opened. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	EItemSortType SortType = EItemSortType::Amount;

	/** Widget class to open when the boat is clicked. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UBoatWidget> Widgetclass;

	/** The widget instance created for this boat. */
	UPROPERTY(Transient)
	TObjectPtr<UBoatWidget> WidgetInstance = nullptr;

	/** Boat widget currently on screen (shared by all boats so only one is open at a time). */
	static TWeakObjectPtr<UUserWidget> CurrentlyOpenWidget;

	/** Tiles spawned to visualize the remaining travel path. */
	UPROPERTY()
	TArray<AMapTiles*> PathVisualsForTravel;

	/** @brief Redraws the remaining travel path from the current path index. */
	void boatPathVisuals();

	/** Whether the storm-route option was chosen for the last travel order (set by AWorldGenerator::SetBoatPathFinding). */
	bool bIsStorm = false;
	
	// ID to identify the boat for the hotkeys, and the different material for each boat
	UPROPERTY(BlueprintReadOnly)
	int boatID;
	
	UPROPERTY(BlueprintReadOnly)
	UMaterialInterface* boatMaterial;
};
