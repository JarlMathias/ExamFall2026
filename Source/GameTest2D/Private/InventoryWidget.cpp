#include "InventoryWidget.h"

#include "boat_blueprint.h"
#include "Inventory.h"
#include "Item.h"
#include "ItemWidget.h"
#include "Components/Button.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"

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
}

void UInventoryWidget::NativeDestruct()
{
	if (Port && Port->Inventory)
	{
		Port->Inventory->OnInventoryChanged.RemoveDynamic(
			this, &UInventoryWidget::RefreshInventory);
	}

	Super::NativeDestruct();
}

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

void UInventoryWidget::OnCloseClicked()
{
	RemoveFromParent();
}

void UInventoryWidget::OnTravelClicked()
{
	// Run boat code here
}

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

void UInventoryWidget::SetPort(AC_PortBase* InPort)
{
	Port = InPort;
}

void UInventoryWidget::SetPortName(FString InName)
{
	PortName = InName;
}
