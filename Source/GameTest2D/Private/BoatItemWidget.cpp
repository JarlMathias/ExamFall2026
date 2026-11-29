#include "BoatItemWidget.h"
#include "boat_blueprint.h"
#include "Cpp_ResourcePointChild.h"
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
		
		if (!Boat->CurrentPortForPath)
		{
			GEngine->AddOnScreenDebugMessage(
		-1,
		2.0f,
		FColor::Green,
		"no port path"
			);
			
			return;
		}
		
		if (Item.ItemData->ItemID == "Driftwood")
		{
			ItemPrice = FMath::RoundToInt32(ItemPrice * Boat->CurrentPortForPath->DriftwoodSellMultiplier);
			// if (Boat->CurrentPortForPath->DriftwoodSellMultiplier < 1.5f)
			// {
			// 	TextPrice->SetColorAndOpacity(FLinearColor::Red);
			// }
			// else
			// {
			// 	TextPrice->SetColorAndOpacity(FLinearColor::Green);
			// }
		}
		else if (Item.ItemData->ItemID == "Tuna")
		{
			ItemPrice = FMath::RoundToInt32(ItemPrice * Boat->CurrentPortForPath->TunaSellMultiplier);
			// if (Boat->CurrentPortForPath->TunaSellMultiplier < 1.5f)
			// {
			// 	TextPrice->SetColorAndOpacity(FLinearColor::Red);
			// }
			// else
			// {
			// 	TextPrice->SetColorAndOpacity(FLinearColor::Green);
			// }
		}
		else if (Item.ItemData->ItemID == "Pearl")
		{
			ItemPrice = FMath::RoundToInt32(ItemPrice * Boat->CurrentPortForPath->PearlSellMultiplier);
			// if (Boat->CurrentPortForPath->PearlSellMultiplier < 1.5f)
			// {
			// 	TextPrice->SetColorAndOpacity(FLinearColor::Red);
			// }
			// else
			// {
			// 	TextPrice->SetColorAndOpacity(FLinearColor::Green);
			// }
		}
		
		TextPrice->SetText(
			FText::Format(
		NSLOCTEXT("Inventory", "ItemPrice", " {0}$"),
				FText::AsNumber(ItemPrice)
			)
		);
		
		
	}
	
	if (TextName)
	{
		TextName->SetText(
			FText::Format(
				FText::FromString(TEXT("{0}:")),
				Item.ItemData->Name
			)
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
	if (!Boat->CurrentPort->IsA(AC_PortBase::StaticClass()) || Boat->CurrentPort->IsA(ACpp_ResourcePointChild::StaticClass())) return;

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
