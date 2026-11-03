#pragma once
#include "GameTest2DGameInstance.h"

class GameTest2DGameInstance;

class Skill
{
public:
	UGameTest2DGameInstance* GI;
	
	Skill(UGameTest2DGameInstance* GameInstance);
	
	FName SkillID;
	
	FString Type;
	
	float SpeedIncreaseValue;
	int32 CapacityIncreaseValue;
	
	void ActivateSkill();
	
	void IncreaseSpeed();
	void IncreaseCapacity();
	
	
};
