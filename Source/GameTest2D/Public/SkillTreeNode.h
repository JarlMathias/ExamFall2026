/** @file SkillTreeNode.h
 * @brief Node type used to build the skill tree. */
#pragma once

#include "Skills.h"
#include "CoreMinimal.h"

/** @brief A node in USkillTree holding a Skill and links to its parent and children.
 * A node can only be unlocked once its parent is unlocked (enforced by USkillTree::UnlockSkill). */
struct FSkillTreeNode
{
	/** The skill this node represents. */
	Skill SkillData;
	/** Parent node, or null for the root. */
	FSkillTreeNode* Parent = nullptr;
	/** Child nodes that require this node to be unlocked. */
	TArray<FSkillTreeNode*> Children;

	/** True once the skill has been unlocked. */
	bool bUnlocked = false;

	/** @brief Creates a locked node for a skill.
	 * @param InSkill Skill stored in the node. */
	explicit FSkillTreeNode(Skill InSkill)
		: SkillData(InSkill)
	{
	}

	/** @brief Marks the node as unlocked and activates its skill. Does not check cost or parent. */
	void UnlockSkill()
	{
		bUnlocked = true;
		SkillData.ActivateSkill();
	}
};

