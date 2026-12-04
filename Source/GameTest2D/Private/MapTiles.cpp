// Fill out your copyright notice in the Description page of Project Settings.

/** @file MapTiles.cpp
 * @brief Implementation of AMapTiles. */


#include "MapTiles.h"

/** @brief Sets up the root mesh component with collision disabled. */
AMapTiles::AMapTiles()
{	
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	SetRootComponent(MeshComponent);
	MeshComponent->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

/** @brief Called when the game starts or when spawned. */
void AMapTiles::BeginPlay()
{
	Super::BeginPlay();
	
}

/** @brief Per-frame update (no custom logic). */
void AMapTiles::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

