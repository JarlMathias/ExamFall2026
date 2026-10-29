#pragma once

#include "CoreMinimal.h"

struct FSkillTreeNode
{
	FName SkillID;
	FSkillTreeNode* Parent = nullptr;
	TArray<FSkillTreeNode*> Children;
	
	bool bUnlocked = false;
	
	explicit FSkillTreeNode(FName InSkillID)
		:SkillID(InSkillID)
	{
		
	}
	
};
