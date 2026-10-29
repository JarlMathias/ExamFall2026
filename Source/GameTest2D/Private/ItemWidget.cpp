#include "ItemWidget.h"

#include "Inventory.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UItemWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (TextPrice)
	{
		int32 ItemPrice = Item.ItemData->CostValue;
		
		TextPrice->SetText(
			FText::Format(
		NSLOCTEXT("Inventory", "ItemPrice", ": {0}"),
				FText::AsNumber(ItemPrice)
			)
		);
	}
	
	if (TextName)
	{
		TextName->SetText(
			FText(Item.ItemData->Name)	
		);
	}
	
	if (TextDescription)
	{
		TextDescription->SetText(
			FText(Item.ItemData->Description)	
		);
	}
	
	if (TextAmount)
	{
		TextAmount->SetText(
			FText::Format(
		NSLOCTEXT("Inventory", "ItemAmount", "Amount: {0}"),
				FText::AsNumber(Item.Amount)
			)
		);
	}
	
	if (BuyButton)
	{
		BuyButton->OnClicked.AddDynamic(
			this, &UItemWidget::OnBuyButtonClicked);
	}
}

void UItemWidget::OnBuyButtonClicked()
{
	Port->Inventory->RemoveItem(Item, 1);
}

void UItemWidget::SetItem(FItem InItem)
{
	Item = InItem;
}

void UItemWidget::SetPort(AC_PortBase* InPort)
{
	Port = InPort;
}
