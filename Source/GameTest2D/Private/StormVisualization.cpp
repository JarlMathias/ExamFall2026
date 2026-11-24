// Fill out your copyright notice in the Description page of Project Settings.


#include "StormVisualization.h"

// Sets default values
AStormVisualization::AStormVisualization()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;
	
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);

}

// Called when the game starts or when spawned
void AStormVisualization::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void AStormVisualization::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

