#include "GameTest2DGameInstance.h"
#include "SkillTree.h"

void UGameTest2DGameInstance::Init()
{
	Super::Init();
	
	Map = Maps().inCSV("Mapcsv2.csv");
	
	SkillTree = NewObject<USkillTree>(this);

	SkillTree->BuildTree(this);
	
	Gold = 100;
}

/*
void UGameTest2DGameInstance::Tick(float DeltaTime)
{
	// Runs every frame
	
	
}

//For tick
TStatId UGameTest2DGameInstance::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(
		UGameTest2DGameInstance,
		STATGROUP_Tickables
	);
}

// For tick
bool UGameTest2DGameInstance::IsTickable() const
{
	return !IsTemplate();
}
*/


void UGameTest2DGameInstance::IncreaseSellPrice(FName ItemID, float Percentage)
{
	// Create initial multiplier at 100% if it does not exist already
    	float& Multiplier = SellPriceMultipliers.FindOrAdd(ItemID, 1.0f);
    	
    	// Convert percentage to multiplier
    	Multiplier *= 1.0f + (Percentage / 100.0f);
}

float UGameTest2DGameInstance::GetSellPriceMultiplier(FName ItemID) const
{
	const float* Multiplier = SellPriceMultipliers.Find(ItemID);
    	
    	// Return 1.0 if item has never been modified.
    	if (Multiplier == nullptr)
    	{
    		return 1.0f;
    	}
    	
    	return *Multiplier;
}
