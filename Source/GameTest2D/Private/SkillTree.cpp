#include "SkillTree.h"
#include "Skills.h"
#include "GameTest2DGameInstance.h"

USkillTree::USkillTree()
{
	Root = nullptr;
	
	GameTest2DGameInstance* GI = Cast<GameTest2DGameInstance>(GetGameInstance());
	
	FSkillTreeNode* Boat =
		AddSkill("BoatRootNode", nullptr);

	FSkillTreeNode* MovementSpeed1 =
		AddSkill("MovementSpeed1", Boat);
	
	FSkillTreeNode* MovementSpeed2 =
		AddSkill("MovementSpeed2", MovementSpeed1);
	FSkillTreeNode* MovementSpeed3 =
		AddSkill("MovementSpeed3", MovementSpeed2);
	

	FSkillTreeNode* CarryCapacity1 =
		AddSkill("CarryCapacity1", Boat);
	
	FSkillTreeNode* CarryCapacity2 =
		AddSkill("CarryCapacity2", CarryCapacity1);
	
	FSkillTreeNode* CarryCapacity3=
		AddSkill("CarryCapacity3", CarryCapacity2);

	

	// The player starts with Boat unlocked.
	UnlockSkill(Boat);
	
}
 USkillTree::~USkillTree()
{
	for (FSkillTreeNode* Node : AllNodes)
	{
		delete Node;
	}
}
FSkillTreeNode* USkillTree::GetRoot() const
{
	return Root;
}
FSkillTreeNode* USkillTree::AddSkill(
	Skill InSkill,
	FSkillTreeNode* Parent)
{
	FSkillTreeNode* NewNode = new FSkillTreeNode(InSkill);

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

bool USkillTree::UnlockSkill(FSkillTreeNode* Node)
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
