/** @file Skills.cpp
 * @brief Implementation of Skill. */
#include "Skills.h"
#include "GameTest2DGameInstance.h"

/** @brief Stores the game instance the skill acts on. */
Skill::Skill(UGameTest2DGameInstance* GameInstance)
{
	GI = GameInstance;
}

/** @brief Dispatches to the effect matching Type. */
void Skill::ActivateSkill()
{
	if (Type == "Speed")
	{
		IncreaseSpeed();
	}
	else if (Type == "Capacity")
	{
		IncreaseCapacity();
	}
	
}

/** @brief Makes all boats faster (lower boatSpeed means faster movement). */
void Skill::IncreaseSpeed()
{
	GI->GlobalBoatSpeed -= SpeedIncreaseValue;
	GI->UpdateBoatSpeed();
	
}

/** @brief Increases all boats' inventory capacity. */
void Skill::IncreaseCapacity()
{
	GI->GlobalBoatCapacity += CapacityIncreaseValue;
	GI->UpdateBoatCapacity();
}


