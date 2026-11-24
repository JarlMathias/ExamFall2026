	#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SkillTreeNode.h"
#include "SkillTree.generated.h"

class UGameTest2DGameInstance;

UCLASS(BlueprintType)
class GAMETEST2D_API USkillTree : public UObject
{
	GENERATED_BODY()

public:
	USkillTree();
	~USkillTree();
	
	void Reset();
	
	void BuildTree(UGameTest2DGameInstance* GameInstance);
	
	FSkillTreeNode* GetRoot() const;

	FSkillTreeNode* AddSkill(Skill InSkill, FSkillTreeNode* Parent);

	bool UnlockSkill(FSkillTreeNode* Node);
	
	UFUNCTION(BlueprintCallable, Category = "SkillTree")
	bool FindNodeByID(FName SkillID, bool& bUnlocked);
	
	UFUNCTION(BlueprintCallable, Category = "SkillTree")
	bool UnlockSkillByID(FName SkillID);

private:

	UPROPERTY()
	TObjectPtr<UGameTest2DGameInstance> GI;

	FSkillTreeNode* Root = nullptr;

	TArray<FSkillTreeNode*> AllNodes;
};