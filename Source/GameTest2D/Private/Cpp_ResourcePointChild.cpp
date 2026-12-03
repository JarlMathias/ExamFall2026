/** @file Cpp_ResourcePointChild.cpp
 * @brief Implementation of ACpp_ResourcePointChild. */

#include "Cpp_ResourcePointChild.h"
#include "Inventory.h"
#include "boat_blueprint.h"
#include "GameTest2DGameInstance.h"
#include "Blueprint/UserWidget.h"
#include "Components/TimelineComponent.h"
#include "Kismet/GameplayStatics.h"
#include "ResourceWidget.h"

/** @brief Default constructor; components come from AC_PortBase. */
ACpp_ResourcePointChild::ACpp_ResourcePointChild()
{


}

/** @brief Sets up the inventory and starts the looping timers. */
void ACpp_ResourcePointChild::BeginPlay()
{
	// Super binds the port click from AC_PortBase
	Super::BeginPlay();
	
	// Only one item type (slot) in this inventory; the stored amount is limited by MaxStorage instead
	Inventory->MaxSize = 1;
	
	
	GetWorldTimerManager().SetTimer(
		GatherTimer,
		this,
		&ACpp_ResourcePointChild::OnGatherFinished,
		GatherInterval,
		true);
	
	 GetWorldTimerManager().SetTimer(
	 	BoatCollectTimer,
		this,
		&ACpp_ResourcePointChild::OnCollectFinished,
		BoatCollectInterval,
		true);
}

/** @brief Gathers resources into the point's storage. */
void ACpp_ResourcePointChild::OnGatherFinished()
{
	
	if (!ResourceItem.ItemData) return;
	
	const int32 Stored = Inventory->GetItemAmount(ResourceItem.ItemData);
	const int32 Space = MaxStorage - Stored;
	
	//checks if there is space in the inventory and if so how much it should Gather
	if (Space <= 0) return;
	Inventory->AddItem(ResourceItem, FMath::Min(GatherAmount, Space));
}

/** @brief Transfers stored resources to docked boats. */
void ACpp_ResourcePointChild::OnCollectFinished()
{
	if (!ResourceItem.ItemData) return;
	int32 Stored = Inventory->GetItemAmount(ResourceItem.ItemData);
	
	if (Stored <= 0) return;
	
	TArray<AActor*> FoundBoats;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), Aboat_blueprint::StaticClass(), FoundBoats);
	
	for (AActor* Actor : FoundBoats)
	{
		Aboat_blueprint* Boat = Cast<Aboat_blueprint>(Actor);
		//"is there a boat here" question/Check
		if (!Boat || Boat->CurrentPort != this || !Boat->atDestination) continue;

		const int32 BoatSpace = Boat->Inventory->MaxSize - Boat->Inventory->GetTotalAmount();
		const int32 Amount = FMath::Min3(BoatCollectAmount, Stored, BoatSpace);
		
		if (Amount <= 0) continue;
		
		//Move from the point to the boat
		if (Inventory->RemoveItem(ResourceItem, Amount))
		{
			Boat->Inventory->AddItem(ResourceItem, Amount);
			Stored -= Amount;
		}
	}
}

/** @brief Opens the resource widget for this point. */
void ACpp_ResourcePointChild::OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	// Close the previously opened widget, if it is still valid.
	if (CurrentlyOpenWidget.IsValid())
	{
		CurrentlyOpenWidget->RemoveFromParent();
	}

	CurrentlyOpenWidget.Reset();

	// Get the local player controller.
	UWorld* World = GetWorld();
	APlayerController* PC = World->GetFirstPlayerController();

	// Create the widget with the player controller as its owner.
	ResourceWidgetInstance = CreateWidget<UResourceWidget>(
		PC,
		ResourceWidgetclass
	);

	if (!IsValid(ResourceWidgetInstance))
	{
		UE_LOG(LogTemp, Error,
			TEXT("Failed to create inventory widget."));
		return;
	}

	ResourceWidgetInstance->SetResourcePoint(this);
	ResourceWidgetInstance->AddToViewport();

	CurrentlyOpenWidget = ResourceWidgetInstance;
	
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
	GI->RefreshWidgets();
}

void ACpp_ResourcePointChild::OnHotKeyClicked()
{
	// Close the previously opened widget, if it is still valid.
	if (CurrentlyOpenWidget.IsValid())
	{
		CurrentlyOpenWidget->RemoveFromParent();
	}

	CurrentlyOpenWidget.Reset();

	// Get the local player controller.
	UWorld* World = GetWorld();
	APlayerController* PC = World->GetFirstPlayerController();

	// Create the widget with the player controller as its owner.
	ResourceWidgetInstance = CreateWidget<UResourceWidget>(
		PC,
		ResourceWidgetclass
	);

	if (!IsValid(ResourceWidgetInstance))
	{
		UE_LOG(LogTemp, Error,
			TEXT("Failed to create inventory widget."));
		return;
	}

	ResourceWidgetInstance->SetResourcePoint(this);
	ResourceWidgetInstance->AddToViewport();

	CurrentlyOpenWidget = ResourceWidgetInstance;
	
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
	GI->RefreshWidgets();
}
