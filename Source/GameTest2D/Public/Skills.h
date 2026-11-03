#pragma once

class Skills
{
public:
	FName SkillID;
	
	FString Type;
	
	float SpeedIncreaseValue;
	int32 CapacityIncreaseValue;
	
	void ActivateSkill();
	
	void IncreaseSpeed();
	void IncreaseCapacity();
	
	
};
