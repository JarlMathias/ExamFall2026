// Fill out your copyright notice in the Description page of Project Settings.


#include "boat_blueprint.h"
#include <vector>
#include <queue>
#include "TimerManager.h"
#include <limits>
#include <stdexcept>
#include <Maps.h>
#include "Kismet/KismetSystemLibrary.h"


// Sets default values
Aboat_blueprint::Aboat_blueprint()
{
	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	
	// Enable ticking
	PrimaryActorTick.bCanEverTick = true;

	// Create root component
	RootComp = CreateDefaultSubobject<USceneComponent>(TEXT("RootComponent"));
	RootComponent = RootComp;

	// Create mesh component
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComp->SetupAttachment(RootComponent);
}

// Called when the game starts or when spawned
void Aboat_blueprint::BeginPlay()
{
	Super::BeginPlay();
	
	// run a* with a map, an start and an end
	inDirections = aStar(Maps().grid, starts, goals); 
	//to make this function dynamic the starts variable and the goals variable need to be changed
	
	// runs the move function
	boatDirections(0);
	
}

// Called every frame
void Aboat_blueprint::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}


// A*
// Finds the cheapest path from start to goal on the grid.
// Returns every tile on the path in order (start and goal included), or an empty list if there is no path
std::vector<std::pair<int, int>> Aboat_blueprint::aStar
(
	const std::vector<std::vector<int>>& grid,
	std::pair<int, int> start,
	std::pair<int, int> goal
)
{
	int rows = grid.size();
	if (rows == 0) throw std::invalid_argument("Grid is empty.");
	int cols = grid[0].size();

	// Validate start and goal
	if (!inBounds(start.first, start.second, rows, cols) || !inBounds(goal.first, goal.second, rows, cols))
	{
		throw std::invalid_argument("Start or goal is out of bounds.");
	}
	if (grid[start.first][start.second] < 0 || grid[goal.first][goal.second] < 0)
	{
		throw std::invalid_argument("Start or goal is blocked.");
	}

	// Movement directions (4-way): up, down, left, right. No diagonal moves
	const int dx[4] = {-1, 1, 0, 0};
	const int dy[4] = {0, 0, -1, 1};

	// Cost map initialized to infinity
	// gCost[x][y] = cheapest cost found so far to reach that tile
	std::vector<std::vector<double>> gCost(rows, std::vector<double>(cols, std::numeric_limits<double>::infinity()));

	// Open set (priority queue)
	// Tiles waiting to be checked, the one with the lowest f is always on top
	std::priority_queue<Node*, std::vector<Node*>, CompareNode> openSet;

	// Start node
	Node* startNode = new Node{
		start.first, start.second, 0.0, heuristic(start.first, start.second, goal.first, goal.second), nullptr
	};
	gCost[start.first][start.second] = 0.0;
	openSet.push(startNode);

	// Keep track of allocated nodes for cleanup
	std::vector<Node*> allNodes;
	allNodes.push_back(startNode);

	// Keep checking the most promising tile until there are none left
	while (!openSet.empty())
	{
		Node* current = openSet.top();
		openSet.pop();

		// Goal reached
		if (current->x == goal.first && current->y == goal.second)
		{
			// Follow the parents from the goal back to the start to build the path
			std::vector<std::pair<int, int>> path;
			while (current)
			{
				path.push_back({current->x, current->y});
				current = current->parent;
			}
			// Cleanup
			for (Node* n : allNodes) delete n;
			// The path was built goal -> start, so flip it to start -> goal
			std::reverse(path.begin(), path.end());
			return path;
		}

		// Explore neighbors
		for (int i = 0; i < 4; ++i)
		{
			int nx = current->x + dx[i];
			int ny = current->y + dy[i];

			if (!inBounds(nx, ny, rows, cols)) continue;
			if (grid[nx][ny] < 0) continue; // Negative cost = blocked

			double tentativeG = current->g + grid[nx][ny]; // Weighted cost

			// Only continue if this is a cheaper way to reach the neighbor than any found before
			if (tentativeG < gCost[nx][ny])
			{
				gCost[nx][ny] = tentativeG;
				Node* neighbor = new Node{nx, ny, tentativeG, heuristic(nx, ny, goal.first, goal.second), current};
				openSet.push(neighbor);
				allNodes.push_back(neighbor);
			}
		}
	}

	// Cleanup if no path found
	for (Node* n : allNodes) delete n;
	return {}; // No path
}

// Sets how long the path is and runs the move function
void Aboat_blueprint::boatDirections(int iteration)
{
	CurrentDirectionIndex = iteration;
	
	boatMove();
}

// Moves the boat to the next tile on the path, then sets a timer to call itself again in 1 second
void Aboat_blueprint::boatMove()
{
	// checks if the boat has reached the end
	if (CurrentDirectionIndex >= inDirections.size()) return;
	
	// converts the directions gotten from the algorithm into a usable vector
	// (one grid tile = 100 world units)
	int xMoveTo = inDirections[CurrentDirectionIndex].first*100;
	int yMoveTO = inDirections[CurrentDirectionIndex].second*100;
	FVector newLocation = FVector(xMoveTo, yMoveTO, 0);
	
	// movement function may be changed with a move component to function
	SetActorLocation(newLocation);
	
	// increases the index to show that the pawn has moved
	CurrentDirectionIndex++;
	
	// wait 1 second before running the function again
	GetWorldTimerManager().SetTimer(
		BoatMoveTimer,
		this,
		&Aboat_blueprint::boatMove,
		1.0f,
		false
	);
}
	// Not used yet: MoveComponentTo could slide the boat smoothly between tiles instead of teleporting.
	// First block is the function signature, second block is an attempt at calling it
	/*
	UKismetSystemLibrary::MoveComponentTo(
		Component,
		TargetLocation,
		TargetRotation,
		bEaseOut,
		bEaseIn,
		Duration,
		bForceShortestRotationPath,
		MoveAction,
		LatentInfo
	);
	*/
	/*
	FLatentActionInfo LatentInfo;
	LatentInfo.CallbackTarget = this;

	UKismetSystemLibrary::MoveComponentTo(
		GetRootComponent(),
		newLocation,
		{0,0,0},
		true,   // Ease Out
		true,   // Ease In
		1.0f,   // Duration
		true,   // Shortest rotation path
		EMoveComponentAction::Move,
		LatentInfo
	);
	*/


// Manhattan distance: steps left/right + steps up/down, fits because the boat can't move diagonally
double Aboat_blueprint::heuristic(int x1, int y1, int x2, int y2)
{
	return std::abs(x1 - x2) + std::abs(y1 - y2);
}

// Checks that x,y is not outside the edges of the grid
bool Aboat_blueprint::inBounds(int x, int y, int rows, int cols)
{
	return x >= 0 && y >= 0 && x < rows && y < cols;
}

// Called to bind functionality to input
void Aboat_blueprint::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
}
