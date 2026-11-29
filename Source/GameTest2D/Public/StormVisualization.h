// Fill out your copyright notice in the Description page of Project Settings.

/** @file StormVisualization.h
 * @brief Actor that visualises a storm on the world map. */

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "StormVisualization.generated.h"

/** @brief Placed storm visual that AWorldGenerator shows or hides depending on the active map.
 *
 * Hidden on every map change and revealed when a storm tile matching
 * #StormType is present. */
UCLASS()
class GAMETEST2D_API AStormVisualization : public AActor
{
	GENERATED_BODY()
	
public:	
	/** @brief Creates a scene root with an attached static mesh. */
	AStormVisualization();

protected:
	/** @brief Called when the game starts or when spawned. */
	virtual void BeginPlay() override;

public:	
	/** @brief Called every frame.
	 * @param DeltaTime Seconds since the last frame. */
	virtual void Tick(float DeltaTime) override;
	
	/** Mesh displaying the storm, attached to #RootComp. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	/** Storm material (not applied in C++; available to Blueprints). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Components")
	UMaterialInterface* Material;
	
	/** Root scene component. */
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;
	
	/** Which storm this actor represents (1-3); must match the storm number derived in AWorldGenerator::ChangeMap(). */
	UPROPERTY(EditAnywhere)
	int StormType = 0;
};
