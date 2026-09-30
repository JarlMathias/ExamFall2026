#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "InputCoreTypes.h"
#include "Item.h"
#include "C_PortBase.generated.h"

// Forward declarations, the full headers are included in the .cpp to keep compile times down
class UBoxComponent;
class UPrimitiveComponent;
class UStaticMeshComponent;
class UUserWidget;

// Event with no parameters that fires every time a port's inventory changes.
// Must be declared above the class, otherwise Unreal's header tool can't find it.
// Blueprints (like WBP_Port) can bind to it to refresh the item list.
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPortInventoryChanged);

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

	//Items inside the ports can be edited from here
	//Set the starting items per port in the Details panel of each placed port
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Port|Inventory")
	TArray<FItem> Items;

	// Fires after AddItem or RemoveItem changes the inventory, bind to it in Blueprint to update the UI
	UPROPERTY(BlueprintAssignable, Category = "Port|Inventory")
	FOnPortInventoryChanged OnInventoryChanged;


	//adds amount of items, if the item already exists it stackes
	//Items are matched by Name
	UFUNCTION(BlueprintCallable, Category = "Port|Inventory")
	void AddItem(const FItem& Item, int32 Amount = 1);

	//removes items
	//returns false (and removes nothing) if the port doesn't have the item or not enough of it
	//the item is deleted from the list when its amount reaches 0
	UFUNCTION(BlueprintCallable, Category = "Port|Inventory")
	bool RemoveItem(const FString& ItemName, int32 Amount = 1);

	//returns how many of the item the port has, 0 if it has none
	UFUNCTION(BlueprintCallable, Category = "Port|Inventory")
	int32 GetItemAmount(const FString& ItemName) const;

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

	// Runs when BoxCollision is clicked, bound in BeginPlay
	// Must be a UFUNCTION so AddDynamic can bind to it
	UFUNCTION()
	void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);

};
