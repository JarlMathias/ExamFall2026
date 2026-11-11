// Fill out your copyright notice in the Description page of Project Settings.


#include "Cpp_ResourcePointChild.h"
#include "Inventory.h"
#include "Components/SphereComponent.h"

ACpp_ResourcePointChild::ACpp_ResourcePointChild()
{
	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	SphereComponent->SetupAttachment(RootComponent);

	// Only used for overlap queries, ignores everything except pawns so the player can pick it up
	SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SphereComponent->SetCollisionObjectType(ECC_WorldDynamic);
	SphereComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	SphereComponent->SetGenerateOverlapEvents(true);
}

void ACpp_ResourcePointChild::BeginPlay()
{
	// Super binds the port click from AC_PortBase
	Super::BeginPlay();

	SphereComponent->OnComponentBeginOverlap.AddDynamic(
		this,
		&ACpp_ResourcePointChild::OnResourceOverlap
		);
}

void ACpp_ResourcePointChild::OnResourceOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep,
	const FHitResult& SweepResult
	)
{
	if (!OtherActor || OtherActor == this)
	{
		return;
	}

	UInventory* PlayerInventory = OtherActor->FindComponentByClass<UInventory>();
	if (!PlayerInventory)
	{
		return;
	}

	PlayerInventory->AddItem(ResourceItem, ResourceAmount);

	if (bDestroyAfterPickup)
	{
		Destroy();
	}
}
