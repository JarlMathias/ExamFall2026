// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "vector"
#include "CoreMinimal.h"

/**
 * 
 */
class GAMETEST2D_API Maps
{
public:
	Maps();
	~Maps();
	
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
