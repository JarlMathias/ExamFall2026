// Fill out your copyright notice in the Description page of Project Settings.


#include "MapTiles.h"

// Sets default values
AMapTiles::AMapTiles()
{	
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	SetRootComponent(MeshComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

// Called when the game starts or when spawned
void AMapTiles::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AMapTiles::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

