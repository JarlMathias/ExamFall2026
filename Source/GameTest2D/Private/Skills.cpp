#include "Skills.h"
#include "GameTest2DGameInstance.h"

Skill::Skill(UGameTest2DGameInstance* GameInstance)
{
	GI = GameInstance;
}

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

void Skill::IncreaseSpeed()
{
	SpeedIncreaseValue = 15;
	GI->GlobalBoatSpeed -= SpeedIncreaseValue;
}

void Skill::IncreaseCapacity()
{
	CapacityIncreaseValue = 5;
	GI->GlobalBoatCapacity += CapacityIncreaseValue;
}


