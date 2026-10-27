// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "vector"
#include "TimerManager.h"
#include "boat_blueprint.generated.h"

// The boat. On BeginPlay it finds a path from starts to goals with A*,
// then moves one tile along the path every second
UCLASS()
class GAMETEST2D_API Aboat_blueprint : public APawn
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	Aboat_blueprint();
	

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
	// Timer used to trigger the next movement
	FTimerHandle BoatMoveTimer;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Root component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	USceneComponent* RootComp;

	// Static mesh component
	UPROPERTY(VisibleAnywhere, Category = "Components")
	UStaticMeshComponent* MeshComp;
	
	//Start
	//UPROPERTY(BlueprintReadWrite) cannot use pair if we need to read it in blueprint
	std::pair<int, int> starts {6,6}; // already variable called start so needed to change
	//Goal
	//UPROPERTY(BlueprintReadWrite) cannot use pair if we need to read it in blueprint
	std::pair<int, int> goals {0,0}; // already variable called goal so needed to change
	
	//this is what a* returns, and is and array of cordinets in the map, needs to be converted to work
	std::vector<std::pair<int, int>> inDirections;
	
	//Setting the length of the move functions
	UFUNCTION(BlueprintCallable)
	void boatDirections(int iteration);
	
	//Moves the pawn function
	UFUNCTION(BlueprintCallable)
	void boatMove();
	
	//A*
	//UFUNCTION(BlueprintCallable) cannot use pair if we need to read it in blueprint
	std::vector<std::pair<int, int>> aStar
	(
		const std::vector<std::vector<int>>& grid,
		std::pair<int, int> start,
		std::pair<int, int> goal
	); 
	
	// One tile that A* has visited
	struct Node
	{
		int x, y;
		double g, h; // g = cost from start, h = heuristic
		Node* parent; // the tile we came from, used to trace the path back when the goal is found

		// total estimated cost of a path through this tile, A* always checks the lowest f first
		double f() const { return g + h; }
	};

	// Sorting rule for the priority queue in aStar.
	// Uses > so the node with the LOWEST f ends up on top (std::priority_queue puts the biggest on top by default)
	struct CompareNode
	{
		bool operator()(const Node* a, const Node* b) const 
		{
			return a->f() > b->f();
		}
	};
	
	// Which step in inDirections the boat moves to next
	int CurrentDirectionIndex = 0;

	// Estimated distance between two tiles (Manhattan distance), used as h in A*
	double heuristic(int x1, int y1, int x2, int y2);

	// Returns true if the tile x,y is inside the grid
	bool inBounds(int x, int y, int rows, int cols);

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

};
