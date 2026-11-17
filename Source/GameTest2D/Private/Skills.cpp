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
	GI->GlobalBoatSpeed -= SpeedIncreaseValue;
	GI->UpdateBoatSpeed();
	
}

void Skill::IncreaseCapacity()
{
	GI->GlobalBoatCapacity += CapacityIncreaseValue;
	GI->UpdateBoatCapacity();
}


