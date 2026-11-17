#include "SkillTree.h"
#include "Skills.h"

USkillTree::USkillTree()
{
	Root = nullptr;
}

USkillTree::~USkillTree()
{
	for (FSkillTreeNode* Node : AllNodes)
	{
		delete Node;
	}

	AllNodes.Empty();
}

void USkillTree::BuildTree(UGameTest2DGameInstance* GameInstance)
{
	if (Root != nullptr)
	{
		return;
	}

	GI = GameInstance;

	// Create skills
	Skill Boat(GI);
	Boat.SkillID = "BoatRootNode";

	Skill Movement1(GI);
	Movement1.SkillID = "MovementSpeed1";
	Movement1.Type = "Speed";
	Movement1.SpeedIncreaseValue = 0.1f;
	
	Skill Movement2(GI);
	Movement1.SkillID = "MovementSpeed2";
	Movement1.Type = "Speed";
	Movement1.SpeedIncreaseValue = 0.1f;
	
	Skill Capacity1(GI);
	Movement1.SkillID = "CarryingCapacity1";
	Movement1.Type = "Capacity";
	Movement1.CapacityIncreaseValue = 5;
	
	Skill Capacity2(GI);
	Movement1.SkillID = "CarryingCapacity2";
	Movement1.Type = "Capacity";
	Movement1.CapacityIncreaseValue = 5;
	
	// Build tree
	FSkillTreeNode* BoatNode = AddSkill(Boat, nullptr);

	FSkillTreeNode* MovementSpeed1 = AddSkill(Movement1, BoatNode);
	
	// Player starts with Boat unlocked
	UnlockSkill(BoatNode);
}

FSkillTreeNode* USkillTree::GetRoot() const
{
	return Root;
}

FSkillTreeNode* USkillTree::AddSkill(
	Skill InSkill,
	FSkillTreeNode* Parent)
{
	FSkillTreeNode* NewNode = new FSkillTreeNode(MoveTemp(InSkill));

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
	if (!Node || Node->bUnlocked)
	{
		return false;
	}

	if (Node->Parent && !Node->Parent->bUnlocked)
	{
		return false;
	}

	Node->UnlockSkill();

	return true;
}

bool USkillTree::FindNodeByID(FName SkillID, bool& bUnlocked)
{
	for (FSkillTreeNode* Node : AllNodes)
	{
		if (Node && Node->SkillData.SkillID == SkillID)
		{
			bUnlocked = Node->bUnlocked;
			return true;
		}
	}

	return false;
}