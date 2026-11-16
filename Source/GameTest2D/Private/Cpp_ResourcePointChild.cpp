// Fill out your copyright notice in the Description page of Project Settings.


#include "Cpp_ResourcePointChild.h"
#include "Inventory.h"
#include "boat_blueprint.h"
#include "Components/TimelineComponent.h"
#include "Kismet/GameplayStatics.h"

ACpp_ResourcePointChild::ACpp_ResourcePointChild()
{

	GatherTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("GatherTimeline"));
	CollectTimeline = CreateDefaultSubobject<UTimelineComponent>(TEXT("CollectTimeline"));
	
}

void ACpp_ResourcePointChild::BeginPlay()
{
	// Super binds the port click from AC_PortBase
	Super::BeginPlay();
	
	//only one item per inventory
	Inventory->MaxSize = 1;
	
	FOnTimelineEvent GatherFinished;
	GatherFinished.BindDynamic(this, &ACpp_ResourcePointChild::OnGatherFinished);
	GatherTimeline->SetTimelineFinishedFunc(GatherFinished);
	GatherTimeline->SetTimelineLength(GatherInterval);
	GatherTimeline->PlayFromStart();
	
	FOnTimelineEvent CollectFinished;
	CollectFinished.BindDynamic(this, &ACpp_ResourcePointChild::OnCollectFinished);
	CollectTimeline->SetTimelineFinishedFunc(CollectFinished);
	CollectTimeline->SetTimelineLength(BoatCollectInterval);
	CollectTimeline->PlayFromStart();
}

void ACpp_ResourcePointChild::OnGatherFinished()
{
	//restarts first so an early return doesn't stop the loop
	GatherTimeline->PlayFromStart();
	
	if (!ResourceItem.ItemData) return;
	
	const int32 Stored = Inventory->GetItemAmount(ResourceItem.ItemData);
	const int32 Space = MaxStorage - Stored;
	
	//checks if there is space in the inventory and if so how much it should Gather
	if (Space <= 0) return;
	Inventory->AddItem(ResourceItem, FMath::Min(GatherAmount, Space));
}

void ACpp_ResourcePointChild::OnCollectFinished()
{
	CollectTimeline->PlayFromStart();
	if (!ResourceItem.ItemData) return;
	int32 Stored = Inventory->GetItemAmount(ResourceItem.ItemData);
	
	if (Stored <= 0) return;
	
	TArray<AActor*> FoundBoats;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), Aboat_blueprint::StaticClass(), FoundBoats);
	
	for (AActor* Actor : FoundBoats)
	{
		Aboat_blueprint* Boat = Cast<Aboat_blueprint>(Actor);
		//same "is there a boat here" question/Check
		if (!Boat || Boat->CurrentPort != this || !Boat->atDestination) continue;

		const int32 BoatSpace = Boat->Inventory->MaxSize - Boat->Inventory->GetTotalAmount();
		const int32 Amount = FMath::Min3(BoatCollectAmount, Stored, BoatSpace);
		
		if (Amount <= 0) continue;
		
		//Move from the point to the boat
		if (Inventory->RemoveItem(ResourceItem, Amount))
		{
			Boat->Inventory->AddItem(ResourceItem, Amount);
			Stored -= Amount;
		}
	}
	
}

