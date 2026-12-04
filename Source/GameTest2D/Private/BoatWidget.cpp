/** @file BoatWidget.cpp
 * @brief Implementation of UBoatWidget (boat inventory list). */
#include "BoatWidget.h"
#include "boat_blueprint.h"
#include "Inventory.h"
#include "Item.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "BoatItemWidget.h"
#include "WorldGenerator.h"
#include "Kismet/GameplayStatics.h"

/** @brief Binds the close button, sets the title and fills the list from the boat inventory. */
void UBoatWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (CloseButton)
	{
		CloseButton->OnClicked.AddDynamic(
			this, &UBoatWidget::OnCloseClicked);
	}
	
	if (WidgetTitle)
	{
		WidgetTitle->SetText(FText::FromString(BoatName));
	}
	
	if (Boat && Boat->Inventory)
	{
		Boat->Inventory->OnInventoryChanged.AddDynamic(
			this, &UBoatWidget::RefreshInventory);

		RefreshInventory();
	}
}

/** @brief Unbinds from the boat inventory and clears the path overlay. */
void UBoatWidget::NativeDestruct()
{
	Super::NativeDestruct();
	
	if (Boat && Boat->Inventory)
	{
		Boat->Inventory->OnInventoryChanged.RemoveDynamic(
			this, &UBoatWidget::RefreshInventory);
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
}

/** @brief Rebuilds the item list from the boat inventory. */
void UBoatWidget::RefreshInventory()
{
	if (!Boat || !Boat->Inventory || !InventoryContainer)
	{
		return;
	}
	
	InventoryContainer->ClearChildren();
	
	for (const FItem& Item : Boat->Inventory->GetItems())
	{
		AddInventorySlot(Item);
	}
}

/** @brief Closes the widget. */
void UBoatWidget::OnCloseClicked()
{
	RemoveFromParent();
}

/** @brief Creates a sell slot widget for Item and adds it to the list. */
void UBoatWidget::AddInventorySlot(FItem Item)
{
	UBoatItemWidget* ItemSlot = CreateWidget<UBoatItemWidget>(GetOwningPlayer(), BoatItemWidgetClass);
	
	if (ItemSlot && InventoryContainer)
	{
		ItemSlot->SetItem(Item);
		ItemSlot->SetBoat(Boat);
		InventoryContainer->AddChild(ItemSlot);
	}
}

/** @brief Sets the displayed boat. */
void UBoatWidget::SetBoat(Aboat_blueprint* InBoat)
{
	Boat = InBoat;
}

/** @brief Sets the title text. */
void UBoatWidget::SetBoatName(FString InBoatName)
{
	BoatName = InBoatName;
}

/** @brief Rebuilds the item list (public wrapper for RefreshInventory). */
void UBoatWidget::Refresh()
{
	RefreshInventory();
}
