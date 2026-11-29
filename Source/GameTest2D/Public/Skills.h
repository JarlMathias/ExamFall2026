/** @file Skills.h
 * @brief Plain C++ skill class used by the skill tree to upgrade global boat stats. */
#pragma once
#include "GameTest2DGameInstance.h"

class UGameTest2DGameInstance;

/** @brief A single upgrade in the skill tree.
 * Its Type decides what ActivateSkill() does: "Speed" improves GlobalBoatSpeed and "Capacity"
 * increases GlobalBoatCapacity on the game instance. Any other type (e.g. the root node) does nothing. */
class Skill
{
public:
	/** Game instance whose global boat stats the skill modifies. */
	UGameTest2DGameInstance* GI;
	
	/** @brief Creates a skill bound to a game instance.
	 * @param GameInstance Game instance to modify when the skill is activated. */
	Skill(UGameTest2DGameInstance* GameInstance);
	
	/** Unique ID of the skill; must match the SkillID used by the skill tree widget. */
	FName SkillID;
	
	/** Skill type: "Speed" or "Capacity". Other values have no effect when activated. */
	FString Type;
	
	/** Amount subtracted from GlobalBoatSpeed (a per-tile time multiplier, so smaller is faster). */
	float SpeedIncreaseValue;
	/** Amount added to GlobalBoatCapacity. */
	int32 CapacityIncreaseValue;
	/** Gold cost of unlocking the skill. */
	int32 Cost;
	
	/** @brief Applies the skill's effect based on Type. */
	void ActivateSkill();
	
	/** @brief Lowers GlobalBoatSpeed by SpeedIncreaseValue (making boats faster) and updates all boats. */
	void IncreaseSpeed();
	/** @brief Raises GlobalBoatCapacity by CapacityIncreaseValue and updates all boat inventories. */
	void IncreaseCapacity();
	
	
};
