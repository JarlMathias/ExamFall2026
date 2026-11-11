// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "vector"
#include <limits>
#include <string>
#include "CoreMinimal.h"
#include "engine/DataTable.h"

/**
 * 
 */
class GAMETEST2D_API Maps
{
public:
	Maps();
	~Maps();
	
	std::vector<std::vector<int>> inCSV(FString inputFile);
	
	
	const std::vector<std::vector<int>> not_in_use_grid = 
	{   
		{1, 1, 1, 1, 1,1,1},
		{1, -1, -1, -1, 2,1,1},
		{1, 1, 2, 1, 2,1,1},
		{2, -1, 2, -1, 2,1,1},
		{1, -1, 2, -1, 2,1,1},
		{1, -1, 2, -1, 2,1,1},
		{1, 1, 1, 1, 1,1,1}
	};
	
	
	double heuristic(int x1, int y1, int x2, int y2) 
	{
		return std::abs(x1 - x2) + std::abs(y1 - y2);
	}

	// Check if position is inside grid bounds
	bool inBounds(int x, int y, int rows, int cols) 
	{
		return x >= 0 && y >= 0 && x < rows && y < cols;
	}
	
	struct Node 
	{
		int x, y;
		double g, h; // g = cost from start, h = heuristic
		Node* parent;

		double f() const { return g + h; }
	};
	
	struct CompareNode 
	{
		bool operator()(const Node* a, const Node* b) const 
		{
			return a->f() > b->f();
		}
	};
	
	std::vector<std::pair<int, int>> aStar(
		const std::vector<std::vector<int>>& grid,
		std::pair<int, int> start,
		std::pair<int, int> goal
	);
	
};
