#include "BoatItemWidget.h"
#include "boat_blueprint.h"
#include "C_PortBase.h"
#include "GameTest2DGameInstance.h"
#include "Inventory.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UBoatItemWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (TextPrice)
	{
		ItemPrice = static_cast<float>(Boat->GetSellValue(Item));
		
		if (Item.ItemData->ItemID == "Driftwood")
		{
			ItemPrice *= Boat->CurrentPortForPath->DriftwoodSellMultiplier;
		}
		else if (Item.ItemData->ItemID == "Tuna")
		{
			ItemPrice *= Boat->CurrentPortForPath->TunaSellMultiplier;
		}
		else if (Item.ItemData->ItemID == "Pearl")
		{
			ItemPrice *= Boat->CurrentPortForPath->PearlSellMultiplier;
		}
		
		TextPrice->SetText(
			FText::Format(
		NSLOCTEXT("Inventory", "ItemPrice", ": {0}$"),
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
	
	if (SellButton)
	{
		SellButton->OnClicked.AddDynamic(
			this, &UBoatItemWidget::OnSellButtonClicked);
	}
}

void UBoatItemWidget::OnSellButtonClicked()
{
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
	
	if (!Boat->atDestination || !Boat->currentBoat) return;
	if (Boat->CurrentPort != Boat->CurrentPortForPath) return;
	
	GI->Gold += ItemPrice;
	Boat->Inventory->RemoveItem(Item, 1);
	GI->GoldUpdate();
}

void UBoatItemWidget::SetItem(FItem InItem)
{
	Item = InItem;
}

void UBoatItemWidget::SetBoat(Aboat_blueprint* InBoat)
{
	Boat = InBoat;
}
