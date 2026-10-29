#include "SkillTree.h"

#include <ThirdParty/ShaderConductor/ShaderConductor/External/DirectXShaderCompiler/include/dxc/DXIL/DxilConstants.h>

#include "MovieSceneSequenceID.h"

FSkillTree::FSkillTree()
{
	Root = nullptr;
	
	FSkillTreeNode* Boat =
		AddSkill("BasicAttack", nullptr);

	FSkillTreeNode* MovementSpeed1 =
		AddSkill("MovementSpeed1", Boat);
	
	FSkillTreeNode* MovementSpeed2 =
		AddSkill("MovementSpeed2", MovementSpeed1);
	FSkillTreeNode* MovementSpeed3 =
		AddSkill("MovementSpeed3", MovementSpeed2);
	

	FSkillTreeNode* CarryCapacity1 =
		AddSkill("CarryCapacity", Boat);
	
	FSkillTreeNode* CarryCapacity2 =
		AddSkill("CarryCapacity", CarryCapacity1);
	
	FSkillTreeNode* CarryCapacity3=
		AddSkill("CarryCapacity", CarryCapacity2);

	

	// The player starts with Boat unlocked.
	UnlockSkill(Boat);
	
}
 FSkillTree::~FSkillTree()
{
	for (FSkillTreeNode* Node : AllNodes)
	{
		delete Node;
	}
}
FSkillTreeNode* FSkillTree::GetRoot() const
{
	return Root;
}
FSkillTreeNode* FSkillTree::AddSkill(
	FName SkillID,
	FSkillTreeNode* Parent)
{
	FSkillTreeNode* NewNode = new FSkillTreeNode(SkillID);

	if (Parent)
	{
		NewNode->Parent = Parent;
		Parent->Children.Add(NewNode);
	}
	else if (!Root)
	{
		Root = NewNode;
	}
	else
	{
		delete NewNode;
		return nullptr;
	}

	AllNodes.Add(NewNode);

	return NewNode;
}

bool FSkillTree::UnlockSkill(FSkillTreeNode* Node)
{
	if (!Node)
	{
		return false;
	}

	if (Node->Parent && !Node->Parent->bUnlocked)
	{
		return false;
	}

	Node->bUnlocked = true;

	return true;
}
