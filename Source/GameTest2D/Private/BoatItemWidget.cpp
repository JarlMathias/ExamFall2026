/** @file BoatItemWidget.cpp
 * @brief Implementation of UBoatItemWidget (sell price display and selling to a port). */
#include "BoatItemWidget.h"
#include "boat_blueprint.h"
#include "Cpp_ResourcePointChild.h"
#include "C_PortBase.h"
#include "GameTest2DGameInstance.h"
#include "Inventory.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

/** @brief Calculates the sell price at the selected port, fills the text fields and binds the sell button. */
void UBoatItemWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (TextPrice)
	{
		// Base sell price (BaseSellValue), then scaled by the selected port's multiplier for the item type
		ItemPrice = static_cast<float>(Boat->GetSellValue(Item));
		
		// No port selected: nothing to price against. NOTE: this early return also skips filling
		// the other texts and binding SellButton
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
			// Disabled: colour the price red/green depending on whether the multiplier is good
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

/** @brief Sells one unit at the current port if the boat is docked at a trading port. */
void UBoatItemWidget::OnSellButtonClicked()
{
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());

	// Only the active boat can sell, and only while docked
	if (!Boat->atDestination || !Boat->currentBoat) return;
	// The price was calculated for CurrentPortForPath, so the boat must be at that port
	if (Boat->CurrentPort != Boat->CurrentPortForPath) return;
	// Resource points are not markets, so selling is not allowed there
	if (!Boat->CurrentPort->IsA(AC_PortBase::StaticClass()) || Boat->CurrentPort->IsA(ACpp_ResourcePointChild::StaticClass())) return;

	GI->Gold += ItemPrice;
	Boat->Inventory->RemoveItem(Item, 1);
	GI->GoldUpdate();
}

/** @brief Sets the displayed item. */
void UBoatItemWidget::SetItem(FItem InItem)
{
	Item = InItem;
}

/** @brief Sets the owning boat. */
void UBoatItemWidget::SetBoat(Aboat_blueprint* InBoat)
{
	Boat = InBoat;
}
