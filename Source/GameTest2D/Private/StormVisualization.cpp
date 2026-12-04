// Fill out your copyright notice in the Description page of Project Settings.

/** @file StormVisualization.cpp
 * @brief Implementation of AStormVisualization. */


#include "StormVisualization.h"

/** @brief Creates the root scene component and attaches the storm mesh to it. */
AStormVisualization::AStormVisualization()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);

}

/** @brief Called when the game starts or when spawned. */
void AStormVisualization::BeginPlay()
{
	Super::BeginPlay();
	
}

/** @brief Per-frame update (no custom logic). */
void AStormVisualization::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

