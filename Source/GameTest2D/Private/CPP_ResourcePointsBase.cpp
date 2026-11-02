// Fill out your copyright notice in the Description page of Project Settings.

#include "CPP_ResourcePointsBase.h"
#include "Inventory.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"



// Sets default values
ACPP_ResourcePointsBase::ACPP_ResourcePointsBase()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SphereComponent = CreateDefaultSubobject<USphereComponent>(TEXT("SphereComponent"));
	RootComponent = SphereComponent;
	
	SphereComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	SphereComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	SphereComponent->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void ACPP_ResourcePointsBase::BeginPlay()
{
	Super::BeginPlay();
	
	SphereComponent->OnComponentBeginOverlap.AddDynamic(
		this, 
		&ACPP_ResourcePointsBase::OnResourceOverlap
		);
}

void ACPP_ResourcePointsBase::OnResourceOverlap(
	UPrimitiveComponent* OverlappedComponent,
	AActor* OtherActor,
	UPrimitiveComponent* OtherComp,
	int32 OtherBodyIndex,
	bool bFromSweep, 
	const FHitResult& SweepResult
	)
{
	if (!OtherActor)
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


// Called every frame
void ACPP_ResourcePointsBase::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

