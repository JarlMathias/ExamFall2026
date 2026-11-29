/** @file InventoryWidget.cpp
 * @brief Implementation of UInventoryWidget (port inventory, buying and travel buttons). */
#include "InventoryWidget.h"
#include "boat_blueprint.h"
#include "Inventory.h"
#include "Item.h"
#include "CoreMinimal.h"
#include "ItemWidget.h"
#include "WorldGenerator.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Kismet/GameplayStatics.h"

/** @brief Binds buttons, fills the item list and shows the path from the current boat to the port. */
void UInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(
			this, &UInventoryWidget::OnCloseClicked);
	}
	
	if (TravelButton)
	{
		TravelButton->OnClicked.AddDynamic(
			this, &UInventoryWidget::OnTravelClicked);
	}
	
	if (NotStormTravelButton)
	{
		NotStormTravelButton->OnClicked.AddDynamic(
			this, &UInventoryWidget::OnNotStormTravelClicked);
	}

	if (WidgetTitle)
	{
		WidgetTitle->SetText(FText::FromString(PortName));
	}

	if (Port && Port->Inventory)
	{
		Port->Inventory->OnInventoryChanged.AddDynamic(
			this, &UInventoryWidget::RefreshInventory);

		RefreshInventory();
	}
	
	// Find the player's current boat, and tell every boat which port is selected for pathing/selling
	Aboat_blueprint* boat = nullptr;
	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);
		
		if (FoundBoat)
		{
			FoundBoat->CurrentPortForPath = Port;
			if (FoundBoat->currentBoat)
			{
				boat = FoundBoat;
			}
		}
	}
	
	// NOTE: Port and boat are dereferenced without null checks; this crashes if no port was set
	// or no boat has currentBoat == true
	FVector portPos = Port->GetTransform().GetLocation();
	FVector boatPos = boat->GetActorLocation();
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen && boat)
	{
		// Clear any old path and draw the path from the boat to this port
		FoundWorldGen->RemoveOverlayOnMap();
		FoundWorldGen->PathVisulization(boatPos.X, boatPos.Y, portPos.X, portPos.Y);
	}
}

/** @brief Unbinds from the port inventory and clears the path overlay. */
void UInventoryWidget::NativeDestruct()
{
	if (Port && Port->Inventory)
	{
		Port->Inventory->OnInventoryChanged.RemoveDynamic(
			this, &UInventoryWidget::RefreshInventory);
	}
	
	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen)
	{
		FoundWorldGen->RemoveOverlayOnMap();
	}
	
	Super::NativeDestruct();
}

/** @brief Rebuilds the item list from the port inventory. */
void UInventoryWidget::RefreshInventory()
{
	if (!Port || !Port->Inventory || !InventoryContainer)
	{
		return;
	}

	InventoryContainer->ClearChildren();

	for (const FItem& Item : Port->Inventory->GetItems())
	{
		AddInventorySlot(Item);
	}
}

/** @brief Closes the widget. */
void UInventoryWidget::OnCloseClicked()
{
	RemoveFromParent();
}

/** @brief Sends the current boat to the port without avoiding storms. */
void UInventoryWidget::OnTravelClicked()
{
	Aboat_blueprint* boat = nullptr;
	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);

		if (FoundBoat && FoundBoat->currentBoat)
		{
			boat = FoundBoat;
			break;
		}
	}
	if (!boat)
	{
		return;
	}
	

	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen)
	{
		FoundWorldGen->SetBoatPathFinding(boat, false);
	}
	
	// false = do not avoid storms
	boat->HandleBoatMove(Port, false);
}

/** @brief Creates an item slot widget for Item and adds it to the list. */
void UInventoryWidget::AddInventorySlot(FItem Item)
{
	UItemWidget* ItemSlot = CreateWidget<UItemWidget>(GetOwningPlayer(), ItemWidgetClass);
	
	if (ItemSlot && InventoryContainer)
	{
		ItemSlot->SetItem(Item);
		ItemSlot->SetPort(Port);
		InventoryContainer->AddChild(ItemSlot);
	}
}

/** @brief Sets the displayed port. */
void UInventoryWidget::SetPort(AC_PortBase* InPort)
{
	Port = InPort;
}

/** @brief Sets the title text. */
void UInventoryWidget::SetPortName(FString InName)
{
	PortName = InName;
}

/** @brief Sends the current boat to the port along a storm-avoiding path. */
void UInventoryWidget::OnNotStormTravelClicked()
{
	Aboat_blueprint* boat = nullptr;
	TArray<AActor*> FoundActors;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundActors
	);
	
	for (AActor* Actor : FoundActors)
	{
		Aboat_blueprint* FoundBoat = Cast<Aboat_blueprint>(Actor);

		if (FoundBoat && FoundBoat->currentBoat)
		{
			boat = FoundBoat;
			break;
		}
	}
	if (!boat)
	{
		return;
	}

	AWorldGenerator* FoundWorldGen = Cast<AWorldGenerator>(
		UGameplayStatics::GetActorOfClass(
			GetWorld(),
			AWorldGenerator::StaticClass())
	);
	if (FoundWorldGen)
	{
		FoundWorldGen->SetBoatPathFinding(boat, false);
	}
	
	// true = avoid storms
	boat->HandleBoatMove(Port, true);
}

/** @brief Rebuilds the item list (public wrapper for RefreshInventory). */
void UInventoryWidget::Refresh()
{
	RefreshInventory();
}