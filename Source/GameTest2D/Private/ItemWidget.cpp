#include "ItemWidget.h"
#include "boat_blueprint.h"
#include "Inventory.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "GameTest2DGameInstance.h"
#include "Kismet/GameplayStatics.h"

void UItemWidget::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (TextPrice)
	{
		ItemPrice = static_cast<float>(Port->GetItemPrice(Item));

		if (Item.ItemData->ItemID == "Driftwood")
		{
			ItemPrice = FMath::RoundToInt32(ItemPrice * Port->DriftwoodSellMultiplier);
		}
		else if (Item.ItemData->ItemID == "Tuna")
		{
			ItemPrice = FMath::RoundToInt32(ItemPrice * Port->TunaSellMultiplier);
		}
		else if (Item.ItemData->ItemID == "Pearl")
		{
			ItemPrice = FMath::RoundToInt32(ItemPrice * Port->PearlSellMultiplier);
		}
		
		TextPrice->SetText(
			FText::Format(
		NSLOCTEXT("Inventory", "ItemPrice", " {0}$"),
				FText::AsNumber(ItemPrice)
			)
		);
		
		UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
		if (GI->Gold >= ItemPrice)
		{
			TextPrice->SetColorAndOpacity(FLinearColor::Green);
		}
		else
		{
			TextPrice->SetColorAndOpacity(FLinearColor::Red);
		}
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
	
	if (BuyButton)
	{
		BuyButton->OnClicked.AddDynamic(
			this, &UItemWidget::OnBuyButtonClicked);
	}
}

void UItemWidget::OnBuyButtonClicked()
{
	UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
	
	TArray<AActor*> FoundBoats;

	UGameplayStatics::GetAllActorsOfClass(
		GetWorld(),
		Aboat_blueprint::StaticClass(),
		FoundBoats
	);

	for (AActor* Actor : FoundBoats)
	{
		Aboat_blueprint* Boat = Cast<Aboat_blueprint>(Actor);

		if (Boat && Boat->currentBoat)
		{
			CurrentBoat = Boat;
			break;
		}
	}
	
	if (CurrentBoat->CurrentPort != Port || !CurrentBoat->atDestination) return;
	
	if (GI->Gold >= ItemPrice && CurrentBoat->Inventory->GetTotalAmount() < CurrentBoat->Inventory->MaxSize)
	{
		GI->Gold -= ItemPrice;
		Port->Inventory->RemoveItem(Item, 1);
		CurrentBoat->Inventory->AddItem(Item, 1);
		GI->GoldUpdate();
	}
	
}

void UItemWidget::SetItem(FItem InItem)
{
	Item = InItem;
}

void UItemWidget::SetPort(AC_PortBase* InPort)
{
	Port = InPort;
}
