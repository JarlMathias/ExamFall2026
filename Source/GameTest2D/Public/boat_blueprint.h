// Fill out your copyright notice in the Description page of Project Settings.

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

UCLASS()
class GAMETEST2D_API Aboat_blueprint : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	Aboat_blueprint();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Timer used to trigger the next movement
	FTimerHandle BoatMoveTimer;

	//Moves the pawn function
	UFUNCTION(BlueprintCallable)
	void boatMove();

public:	
	// Current boat
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Set in editor")
	bool currentBoat = false;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Boat")
	FString boatName;
	
	// Inventory
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventory> Inventory = nullptr;
	
	virtual int32 GetSellValue(const FItem& Item) const
	{
		return Item.ItemData ? Item.ItemData->BaseSellValue : 0;
	}
	
	// Port destination reference
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	TObjectPtr<AC_PortBase> CurrentPort = nullptr;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
    TObjectPtr<AC_PortBase> CurrentPortForPath = nullptr;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	bool atDestination = false;
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Root component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;
	
	// Static mesh component
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	UPROPERTY(EditAnywhere, Category="Components")
	UMaterialInterface* OverlayMaterial;
	
	//On Click collision to select box
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;
	
	UFUNCTION()
	void onBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);
	
	//this is what a* returns, and is and array of coordinates in the map, set by the astar function, used in boat move
	std::vector<std::pair<int, int>> inDirections;
	
	//Setting the length of the move functions
	void boatDirections(int iteration, const std::vector<std::vector<int>>& inGrid, int xGoal, int yGoal);
	
	//Function to handle boat interactions with potential hazards
	void CheckTileBoatOn();
	
	//Which function runs from the BoatMoveEvent event dispatcher
	UFUNCTION()
	void HandleBoatMove(AC_PortBase* port, bool bAvoidStorm);
	
	void SetBoatRotation();
	
	FRotator ToTurnRot = {0, 0, 0};
	
	// Needed for the move function
	int CurrentDirectionIndex = 0;
	
	int stormOnlyHitOnce = 0;
	
	//Might be needed for the skill tree, is used in the moveComponentTo function "SMALLER IS FASTER"
	UPROPERTY(EditAnywhere)
	float boatSpeed = 1.f;
	
	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	EItemSortType SortType = EItemSortType::Amount;
	
	// Which widget to open when the port is clicked (set to WBP_Port in the Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UBoatWidget> Widgetclass;
	
	UPROPERTY(Transient)
	TObjectPtr<UBoatWidget> WidgetInstance = nullptr;
	
	static TWeakObjectPtr<UUserWidget> CurrentlyOpenWidget;
	
	//For PathVisuals
	UPROPERTY()
	TArray<AMapTiles*> PathVisualsForTravel;
	
	void boatPathVisuals();
	
	bool bIsStorm = false;
};
