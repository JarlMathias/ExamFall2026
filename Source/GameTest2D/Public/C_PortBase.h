#pragma once

#include "CoreMinimal.h"
#include "IDetailTreeNode.h"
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

// For exposing sort types to unreal
UENUM(BlueprintType)
enum class EItemSortType : uint8
{
	CostValue,
	BaseSellValue,
	Amount
};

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
	static TWeakObjectPtr<UUserWidget> CurrentlyOpenWidget;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FString PortName;
	
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TObjectPtr<UInventory> Inventory = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	float DriftwoodSellMultiplier = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	float TunaSellMultiplier = 1.0f;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	float PearlSellMultiplier = 1.0f;

	virtual int32 GetItemPrice(const FItem& Item) const
	{
		return Item.ItemData ? Item.ItemData->CostValue : 0;
	}

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	USceneComponent* RootComp;
	
	// Invisible box that receives the mouse clicks, this is the root component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UBoxComponent* BoxCollision;

	// The visual of the port, has no collision so it doesn't block the clicks
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Port")
	UStaticMeshComponent* PortMesh;

	// Which widget to open when the port is clicked (set to WBP_Port in the Blueprint)
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	TSubclassOf<UInventoryWidget> Widgetclass;

	// The widget this port created last time it was clicked
	// Transient = not saved with the level, it only exists while playing
	UPROPERTY(Transient)
	TObjectPtr<UInventoryWidget> WidgetInstance = nullptr;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Widget")
	EItemSortType SortType = EItemSortType::Amount;
	
	// Runs when BoxCollision is clicked, bound in BeginPlay
	// Must be a UFUNCTION so AddDynamic can bind to it
	UFUNCTION()
	virtual void OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed);
};
