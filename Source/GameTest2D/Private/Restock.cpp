/** @file Restock.cpp
 * @brief Implementation of ARestock: periodic port restocking and sell multiplier randomization. */

#include "Restock.h"

#include "C_PortBase.h"
#include "GameTest2DGameInstance.h"
#include "Inventory.h"
#include "Item.h"
#include "Kismet/GameplayStatics.h"

/** @brief Collects all ports, saves their original inventories and starts the restock timer. */
void ARestock::BeginPlay()
{
    Super::BeginPlay();

    TArray<AActor*> FoundPorts;

    UGameplayStatics::GetAllActorsOfClass(
        GetWorld(),
        AC_PortBase::StaticClass(),
        FoundPorts
    );

    for (AActor* Actor : FoundPorts)
    {
        AC_PortBase* Port = Cast<AC_PortBase>(Actor);

        if (!IsValid(Port) || !IsValid(Port->Inventory))
        {
            continue;
        }

        Ports.Add(Port);

        // Save a copy of the original inventory
        TArray<FItem> Items = Port->Inventory->GetItems();

        OriginalInventories.Add(Items);
    }
    
    UpdateInventories();

    // Restock every RestockInterval seconds (looping)
    GetWorldTimerManager().SetTimer(
        InventoryTimerHandle,
        this,
        &ARestock::UpdateInventories,
        RestockInterval,
        true
    );
}


/** @brief Restocks depleted port items and re-rolls each port's sell multipliers. */
void ARestock::UpdateInventories()
{
    for (int32 i = 0; i < Ports.Num(); i++)
    {
        if (!Ports[i].IsValid())
        {
            continue;
        }

        AC_PortBase* Port = Ports[i].Get();

        if (!IsValid(Port->Inventory))
        {
            continue;
        }

        if (!OriginalInventories.IsValidIndex(i))
        {
            continue;
        }

        TArray<FItem> CurrentItems = Port->Inventory->GetItems();

        // Loop through the ORIGINAL inventory, so items that were sold out completely are also restocked
        for (const FItem& OItem : OriginalInventories[i])
        {
            int32 CurrentAmount = 0;

            // Search for the item in the current inventory
            const FItem* CurrentItem = CurrentItems.FindByPredicate(
                [&OItem](const FItem& Item)
                {
                    return Item.ItemData->ItemID == OItem.ItemData->ItemID;
                }
            );

            // If found, get its current amount
            if (CurrentItem)
            {
                CurrentAmount = CurrentItem->Amount;
            }

            // Only restock if amount has decreased
            if (CurrentAmount < OItem.Amount)
            {
                // Roll a new amount within +/-4 of the original (never below 0)
                int32 MinAmount = FMath::Max(
                    0,
                    OItem.Amount - 4
                );

                int32 MaxAmount = OItem.Amount + 4;

                int32 NewAmount = FMath::RandRange(
                    MinAmount,
                    MaxAmount
                );

                if (NewAmount > CurrentAmount)
                {
                    // Add the difference; AddItem creates the item if it doesn't exist
                    FItem ItemToAdd = OItem;

                    Port->Inventory->AddItem(
                        ItemToAdd,
                        NewAmount - CurrentAmount
                    );
                }
            }
        }
        
        // Re-roll sell multipliers between 0.5 and 2.0, rounded to one decimal
        Port->DriftwoodSellMultiplier =FMath::RoundToFloat(FMath::RandRange(1.0f, 2.0f) * 10.0f) / 10.0f;
        Port->TunaSellMultiplier = FMath::RoundToFloat(FMath::RandRange(1.0f, 1.5f) * 10.0f) / 10.0f;
        Port->PearlSellMultiplier = FMath::RoundToFloat(FMath::RandRange(0.5f, 2.0f) * 10.0f) / 10.0f;
        
        // Update open widgets with the new stock and prices
        UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
        GI->RefreshWidgets();
    }
}