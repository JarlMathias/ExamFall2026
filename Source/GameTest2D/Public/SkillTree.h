#pragma once

#include "CoreMinimal.h"
#include "SkillTreeNode.h"

/*
 *Expose skilltreet i unreal editor.
 *Lag funksjonen til hvert "skill" i en separat cpp klase som kan hete "skills"
 *I unreal editor kan man hvelge hvilke skills man vil adde i treet
*/


class FSkillTree
{
public:
	FSkillTree();
	~FSkillTree();
	
	FSkillTreeNode* GetRoot() const;
	
	FSkillTreeNode* AddSkill( FName SkillID, FSkillTreeNode* Parent );
	bool UnlockSkill(FSkillTreeNode* Node);
	
private:
	FSkillTreeNode* Root;
	
	TArray<FSkillTreeNode*> AllNodes;
	
	
};