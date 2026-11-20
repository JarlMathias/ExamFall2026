
#include "Restock.h"

#include "C_PortBase.h"
#include "GameTest2DGameInstance.h"
#include "Inventory.h"
#include "Item.h"
#include "Kismet/GameplayStatics.h"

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

    GetWorldTimerManager().SetTimer(
        InventoryTimerHandle,
        this,
        &ARestock::UpdateInventories,
        RestockInterval,
        true
    );
}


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

        // Loop through ORIGINAL inventory instead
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
                    // AddItem creates the item if it doesn't exist
                    FItem ItemToAdd = OItem;

                    Port->Inventory->AddItem(
                        ItemToAdd,
                        NewAmount - CurrentAmount
                    );
                }
            }
        }
        
        Port->DriftwoodSellMultiplier = FMath::RoundToFloat(FMath::RandRange(1.0f, 2.0f) * 10.0f) / 10.0f;
        Port->TunaSellMultiplier = FMath::RoundToFloat(FMath::RandRange(1.0f, 2.0f) * 10.0f) / 10.0f;
        Port->PearlSellMultiplier = FMath::RoundToFloat(FMath::RandRange(1.0f, 2.0f) * 10.0f) / 10.0f;
        
        UGameTest2DGameInstance* GI = Cast<UGameTest2DGameInstance>(GetGameInstance());
        GI->RefreshWidgets();
    }
}