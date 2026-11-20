#pragma once
#include "GameTest2DGameInstance.h"

class UGameTest2DGameInstance;

class Skill
{
public:
	UGameTest2DGameInstance* GI;
	
	Skill(UGameTest2DGameInstance* GameInstance);
	
	FName SkillID;
	
	FString Type;
	
	float SpeedIncreaseValue;
	int32 CapacityIncreaseValue;
	int32 Cost;
	
	void ActivateSkill();
	
	void IncreaseSpeed();
	void IncreaseCapacity();
	
	
};
