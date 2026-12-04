// Fill out your copyright notice in the Description page of Project Settings.

/** @file Maps.h
 * @brief CSV map loading and weighted A* pathfinding on integer cost grids. */

#pragma once

#include "vector"
#include <limits>
#include <string>
#include "CoreMinimal.h"
#include "engine/DataTable.h"

/** @brief Utility class for loading map grids from CSV and finding paths on them.
 *
 * Grids are indexed as grid[x][y] (x = row, y = column). Positive cells are the cost of
 * entering that cell; negative cells are impassable. */
class GAMETEST2D_API Maps
{
public:
	/** @brief Default constructor. */
	Maps();
	/** @brief Destructor. */
	~Maps();
	
	/** @brief Loads an integer grid from a CSV file in the project Content directory.
	 * Cells that parse as 0 (including non-numeric cells) are stored as -1 (impassable).
	 * @param inputFile Path relative to the Content directory, e.g. "maps/DefaultMap.csv".
	 * @return The grid as rows of ints, or an empty grid if the file could not be loaded. */
	std::vector<std::vector<int>> inCSV(FString inputFile);
	
	
	/** @brief Manhattan distance heuristic for A*.
	 * @param x1 First X. @param y1 First Y. @param x2 Second X. @param y2 Second Y.
	 * @return |x1 - x2| + |y1 - y2|. */
	double heuristic(int x1, int y1, int x2, int y2) 
	{
		return std::abs(x1 - x2) + std::abs(y1 - y2);
	}

	/** @brief Checks whether a position is inside the grid bounds.
	 * @param x Row index. @param y Column index. @param rows Number of rows. @param cols Number of columns.
	 * @return True if 0 <= x < rows and 0 <= y < cols. */
	bool inBounds(int x, int y, int rows, int cols) 
	{
		return x >= 0 && y >= 0 && x < rows && y < cols;
	}
	
	/** @brief A* search node. */
	struct Node 
	{
		int x, y;     ///< Grid coordinates.
		double g, h;  ///< g = accumulated cost from start, h = heuristic estimate to goal.
		Node* parent; ///< Previous node on the path (nullptr for the start node).

		/** @brief Total estimated cost.
		 * @return g + h. */
		double f() const { return g + h; }
	};
	
	/** @brief Comparator making std::priority_queue a min-heap on Node::f(). */
	struct CompareNode 
	{
		bool operator()(const Node* a, const Node* b) const 
		{
			return a->f() > b->f();
		}
	};
	
	/** @brief Finds the cheapest 4-directional path using A*.
	 * Entering a cell costs its grid value; negative cells are blocked.
	 * @param grid Cost grid indexed grid[x][y].
	 * @param start Start cell (x, y).
	 * @param goal Goal cell (x, y).
	 * @return Cells from start to goal inclusive, or an empty vector if no path exists.
	 * @throws std::invalid_argument If the grid is empty, or start/goal are out of bounds or blocked. */
	std::vector<std::pair<int, int>> aStar(
		const std::vector<std::vector<int>>& grid,
		std::pair<int, int> start,
		std::pair<int, int> goal
	);
	
};
