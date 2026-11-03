#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "C_PortBase.generated.h"


DECLARE_DYNAMIC_MULTICAST_DELEGATE_FourParams(
	FBoatMoveEvent,
	int, portX,
	int, portY,
	int, goalX,
	int, goalY
)

// Forward declarations, the full headers are included in the .cpp to keep compile times down
class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class UUserWidget;
class UInventory;

// Base class for every port on the map.
// Clicking the port opens its widget and each port has its own list of items.
UCLASS()
class GAMETEST2D_API AC_PortBase : public AActor
{
	GENERATED_BODY()


public:
	// Sets default values for this actor's properties
	AC_PortBase();

	// The port widget that is open right now (shared by all ports, so only one can be open at a time).
	// Static, so ACPP_ClickAbleMapArea can also close it when the map is clicked.
	static UUserWidget* CurrentlyOpenWidget;



protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	// Invisible box that receives the mouse clicks, this is the root component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;

	// The visual of the port, has no collision so it doesn't block the clicks
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UStaticMeshComponent* PortMesh;

	// Which widget to open when the port is clicked (set to WBP_Port in the Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UUserWidget> Widgetclass;

	// The widget this port created last time it was clicked
	// Transient = not saved with the level, it only exists while playing
	UPROPERTY(Transient)
	UUserWidget* WidgetInstance;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	UInventory* Inventory;

	
	// Runs when BoxCollision is clicked, bound in BeginPlay
	// Must be a UFUNCTION so AddDynamic can bind to it
	UFUNCTION()
	void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);
	
public:
	
	// Event Dispatcher	
	UPROPERTY(BlueprintAssignable, Category = "Events")
	FBoatMoveEvent BoatMoveEvent;
	
	// Runs the event dispatcher
	void boatMove(int portX, int portY, int goalX, int goalY);
	
	//Debug, delete when finished/ can be used as the goal variables
	UPROPERTY(EditAnywhere, meta = (ClampMin = "0", ClampMax = "4899"))
	int setInEditiorGoalY = 2900;
	UPROPERTY(EditAnywhere, meta = (ClampMin = "0", ClampMax = "4899"))
	int setInEditiorGoalX = 2900;
};
