// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "vector"
#include "CoreMinimal.h"

/**
 * Holds the grid the boat uses for pathfinding (A* in Aboat_blueprint).
 * Plain C++ class (not a UCLASS), so it can't be used in Blueprints.
 */
class GAMETEST2D_API Maps
{
public:
	Maps();
	~Maps();

	// The map as a grid, read as grid[x][y]. Each number is the cost of moving into that tile:
	//  1  = normal water
	//  2+ = more expensive tiles, A* avoids them if a cheaper way exists
	// -1  = blocked, the boat can never go there
	// One tile is 100 units in the world (see Aboat_blueprint::boatMove)
	std::vector<std::vector<int>> grid =
	{
		{1, 1, 1, 1, 1,1,1},
		{1, -1, -1, -1, 5,1,1},
		{1, 1, 2, 1, 3,1,1},
		{5, -1, 2, -1, 2,1,1},
		{1, -1, 2, -1, 2,1,1},
		{1, -1, 2, -1, 2,1,1},
		{1, 1, 1, 1, 1,1,1}
	};

};
