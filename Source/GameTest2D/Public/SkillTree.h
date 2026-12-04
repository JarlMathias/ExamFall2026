/** @file SkillTree.h
 * @brief Skill tree that owns the skill nodes and handles unlocking skills with gold. */
	#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "SkillTreeNode.h"
#include "SkillTree.generated.h"

class UGameTest2DGameInstance;

/** @brief Tree of boat upgrades owned by UGameTest2DGameInstance.
 * The root "BoatRootNode" has two branches: Speed I -> Speed II and Capacity I -> Capacity II.
 * Nodes are heap-allocated and owned by this object (deleted in the destructor and Reset()). */
UCLASS(BlueprintType)
class GAMETEST2D_API USkillTree : public UObject
{
	GENERATED_BODY()

public:
	/** @brief Creates an empty tree. */
	USkillTree();
	/** @brief Deletes all nodes. */
	~USkillTree();
	
	/** @brief Deletes all nodes and rebuilds the tree from scratch (all skills locked except the root). */
	void Reset();
	
	/** @brief Creates the skills and tree structure and unlocks the root. Does nothing if already built.
	 * @param GameInstance Game instance that the skills modify and that pays for unlocks. */
	void BuildTree(UGameTest2DGameInstance* GameInstance);
	
	/** @brief Gets the root node.
	 * @return The root node, or null if the tree has not been built. */
	FSkillTreeNode* GetRoot() const;

	/** @brief Adds a skill as a new node.
	 * @param InSkill Skill to add.
	 * @param Parent Parent node, or null to make it the root.
	 * @return The new node, or null if Parent is null and a root already exists. */
	FSkillTreeNode* AddSkill(Skill InSkill, FSkillTreeNode* Parent);

	/** @brief Unlocks a node if it is locked, its parent is unlocked and the player can afford it; deducts the cost.
	 * @param Node Node to unlock.
	 * @return True if the node was unlocked. */
	bool UnlockSkill(FSkillTreeNode* Node);
	
	/** @brief Finds the node whose SkillID matches the given ID (e.g. the SkillID set on a widget button).
	 * @param SkillID ID to search for.
	 * @param bUnlocked Out: whether the found node is unlocked (unchanged if not found).
	 * @return True if a matching node was found. */
	UFUNCTION(BlueprintCallable, Category = "SkillTree")
	bool FindNodeByID(FName SkillID, bool& bUnlocked);
	
	/** @brief Unlocks the node with the given ID; used by the skill tree widget when a button is pressed.
	 * @param SkillID ID of the skill to unlock.
	 * @return True if the skill was found and unlocked. */
	UFUNCTION(BlueprintCallable, Category = "SkillTree")
	bool UnlockSkillByID(FName SkillID);

private:

	/** Game instance that the skills modify and that pays for unlocks. */
	UPROPERTY()
	TObjectPtr<UGameTest2DGameInstance> GI;

	/** Root node of the tree. */
	FSkillTreeNode* Root = nullptr;

	/** All nodes in the tree (owned; used for lookups by ID and cleanup). */
	TArray<FSkillTreeNode*> AllNodes;
};