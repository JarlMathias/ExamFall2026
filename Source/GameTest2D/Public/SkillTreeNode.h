#pragma once

#include "Skills.h"
#include "CoreMinimal.h"

struct FSkillTreeNode
{
	Skill SkillData;
	FSkillTreeNode* Parent = nullptr;
	TArray<FSkillTreeNode*> Children;

	bool bUnlocked = false;

	explicit FSkillTreeNode(Skill InSkill)
		: SkillData(InSkill)
	{
	}

	void UnlockSkill()
	{
		bUnlocked = true;
		SkillData.ActivateSkill();
	}
};

