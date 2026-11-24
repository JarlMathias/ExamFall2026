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

void UBoatWidget::OnCloseClicked()
{
	RemoveFromParent();
}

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

void UBoatWidget::SetBoat(Aboat_blueprint* InBoat)
{
	Boat = InBoat;
}

void UBoatWidget::SetBoatName(FString InBoatName)
{
	BoatName = InBoatName;
}

void UBoatWidget::Refresh()
{
	RefreshInventory();
}
