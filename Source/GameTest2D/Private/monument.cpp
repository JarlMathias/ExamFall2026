// Fill out your copyright notice in the Description page of Project Settings.


#include "monument.h"
#include "Components/BoxComponent.h"

// Sets default values
Amonument::Amonument()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Create the click box and make it the root, so everything else is attached to it
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	RootComponent = BoxCollision;

	// Only used for traces (no physics) and only blocks the Visibility channel.
	// Mouse clicks trace on Visibility, so this makes the box clickable without colliding with anything else
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// Create the mesh and attach it to the box, no collision so the box gets the clicks
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

}

// Called when the game starts or when spawned
void Amonument::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void Amonument::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	BoxCollision->OnClicked.AddDynamic(this, &Amonument::OnBoxClicked);

}

void Amonument::OnBoxClicked(UPrimitiveComponent* TouchedComponent, FKey ButtonPressed)
{
	
}

void Amonument::startBuildingMonument(int finished)
{
	if (finished == 0)
	{
		Mesh->SetMaterial(0, BuildingMaterial);
	}
	
	if (finished == 1)
	{
		Mesh->SetMaterial(0, CompledMaterial);
	}
}

