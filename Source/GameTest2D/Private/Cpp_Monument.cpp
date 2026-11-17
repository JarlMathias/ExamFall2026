// Fill out your copyright notice in the Description page of Project Settings.


#include "Cpp_Monument.h"
#include "Components/BoxComponent.h"
#include "Components/StaticMeshComponent.h"

// Sets default values
ACpp_Monument::ACpp_Monument()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;


	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	// Create the click box and make it the root, so everything else is attached to it
	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	BoxCollision->SetupAttachment(RootComponent);

	// Only used for traces (no physics) and only blocks the Visibility channel.
	// Mouse clicks trace on Visibility, so this makes the box clickable without colliding with anything else
	BoxCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	BoxCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	BoxCollision->SetCollisionResponseToChannel(ECC_Visibility, ECR_Block);

	// Create the mesh and attach it to the box, no collision so the box gets the clicks
	MonumentMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("PortMesh"));
	MonumentMesh->SetupAttachment(RootComponent);
	MonumentMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void ACpp_Monument::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ACpp_Monument::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

