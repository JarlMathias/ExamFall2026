// Fill out your copyright notice in the Description page of Project Settings.

/** @file Maps.cpp
 * @brief Implementation of Maps: CSV loading and A* pathfinding. */


#include "Maps.h"
#include <stdexcept>
#include <queue>
#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "Serialization/Csv/CsvParser.h"

Maps::Maps()
{
}

Maps::~Maps()
{
}

/** @brief Parses the CSV into an int grid, mapping 0 to -1 (impassable). */
std::vector<std::vector<int>> Maps::inCSV(FString inputFile)
{
    std::vector<std::vector<int>> data;
    
    FString FilePath = FPaths::ProjectContentDir() / inputFile;
    FString CSVContent;
    
    // Bail out with an empty grid if the file cannot be read
    if (!FFileHelper::LoadFileToString(CSVContent, *FilePath))
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to load CSV: %s"), *FilePath);
        return data;
    }
    
    FCsvParser CsvParser(CSVContent);
    const FCsvParser::FRows& Rows = CsvParser.GetRows();
    
    // Reserve space up front to avoid reallocations
    data.reserve(Rows.Num());
    
    for (const auto Row : Rows)
    {
        std::vector<int> IntRow;
        IntRow.reserve(Row.Num());

        for (const TCHAR* Cell : Row)
        {
            // Convert string pointer directly to integer
            int Value = FCString::Atoi(Cell);
            // 0 (or unparsable text) means impassable
            if (Value == 0) Value = -1;
            IntRow.push_back(Value);
        }
            
        data.push_back(std::move(IntRow));
    }
    return data;
}


/** @brief A* search over a weighted grid; see header for details. */
std::vector<std::pair<int, int>> Maps::aStar(
    const std::vector<std::vector<int>>& grid, 
    std::pair<int, int> start,
	std::pair<int, int> goal)
{
	{
    int rows = grid.size();
    if (rows == 0) throw std::invalid_argument("Grid is empty.");
    int cols = grid[0].size();

    // Validate start and goal
	bool validStart{inBounds(start.first, start.second, rows, cols)};
	bool validGoal{inBounds(goal.first, goal.second, rows, cols)};
    if (!validStart || !validGoal) 
    {
        throw std::invalid_argument("Start or goal is out of bounds.");
    }
    if (grid[start.first][start.second] < 0 || grid[goal.first][goal.second] < 0) 
    {
        throw std::invalid_argument("Start or goal is blocked.");
    }

    // Movement directions (4-way)
    const int dx[4] = {-1, 1, 0, 0};
    const int dy[4] = {0, 0, -1, 1};

    // Cost map initialized to infinity
    std::vector<std::vector<double>> gCost(rows, std::vector<double>(cols, std::numeric_limits<double>::infinity()));

    // Open set (priority queue)
    std::priority_queue<Node*, std::vector<Node*>, CompareNode> openSet;

    // Start node
    Node* startNode = new Node{start.first, start.second, 0.0, heuristic(start.first, start.second, goal.first, goal.second), nullptr};
    gCost[start.first][start.second] = 0.0;
    openSet.push(startNode);

    // Keep track of allocated nodes for cleanup
    std::vector<Node*> allNodes;
    allNodes.push_back(startNode);

    while (!openSet.empty()) 
    {
        Node* current = openSet.top();
        openSet.pop();

        // Goal reached
        if (current->x == goal.first && current->y == goal.second) 
        {
            std::vector<std::pair<int, int>> path;
            while (current) 
            {
                path.push_back({current->x, current->y});
                current = current->parent;
            }
            // Cleanup
            for (Node* n : allNodes) delete n;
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
    return {}; // No paths
}
}
