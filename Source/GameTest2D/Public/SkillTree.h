#pragma once

#include "CoreMinimal.h"
#include "SkillTreeNode.h"

/*
 *Expose skilltreet i unreal editor.
 *Lag funksjonen til hvert "skill" i en separat cpp klase som kan hete "skills"
 *I unreal editor kan man hvelge hvilke skills man vil adde i treet
*/

UCLASS(BlueprintType)
class GameTest2DGameInstanceAPI USkillTree : public UObject
{
	
	GENERATED_BODY()
public:
	USkillTree();
	~USkillTree();
	
	FSkillTreeNode* GetRoot() const;
	
	FSkillTreeNode* AddSkill(Skill InSkill, FSkillTreeNode* Parent );
	bool UnlockSkill(FSkillTreeNode* Node);
	
private:
	FSkillTreeNode* Root;
	
	TArray<FSkillTreeNode*> AllNodes;
	
	
};