#include "SkillTree.h"
#include "GameTest2DGameInstance.h"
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

void USkillTree::Reset()
{
	for (FSkillTreeNode* Node : AllNodes)
	{
		delete Node;
	}

	AllNodes.Empty();
	Root = nullptr;
	
	if (GI)
	{
		BuildTree(GI);
	}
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
	Boat.Cost = 0;

	Skill Movement1(GI);
	Movement1.SkillID = "Speed I";
	Movement1.Type = "Speed";
	Movement1.SpeedIncreaseValue = 0.3f;
	//Update it manually in WBP if you change the value-- need to be fixed later
	Movement1.Cost = 50;

	Skill Movement2(GI);
	Movement2.SkillID = "Speed II";
	Movement2.Type = "Speed";
	Movement2.SpeedIncreaseValue = 0.3f;
	//Update it manually in WBP if you change the value-- need to be fixed later
	Movement2.Cost = 150;

	Skill Capacity1(GI);
	Capacity1.SkillID = "Capacity I";
	Capacity1.Type = "Capacity";
	Capacity1.CapacityIncreaseValue = 5;
	//Update it manually in WBP if you change the value-- need to be fixed later
	Capacity1.Cost = 50;
	
	Skill Capacity2(GI);
	Capacity2.SkillID = "Capacity II";
	Capacity2.Type = "Capacity";
	Capacity2.CapacityIncreaseValue = 5;
	//Update it manually in WBP if you change the value-- need to be fixed later
	Capacity2.Cost = 150;

	// Build tree
	FSkillTreeNode* BoatNode = AddSkill(Boat, nullptr);

	FSkillTreeNode* MovementSpeed1 = AddSkill(Movement1, BoatNode);
	AddSkill(Movement2, MovementSpeed1);

	FSkillTreeNode* CapacityNode1 = AddSkill(Capacity1, BoatNode);
	AddSkill(Capacity2, CapacityNode1);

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

	if (GI->Gold < Node->SkillData.Cost) return false;
	GI->Gold -= Node->SkillData.Cost;
	Node->UnlockSkill();

	return true;
}

// Finds skillID with similar widget SkillId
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

// Used by widget when pressed

bool USkillTree::UnlockSkillByID(FName SkillID)
{
	for (FSkillTreeNode* Node : AllNodes)
	{
		if (Node && Node->SkillData.SkillID == SkillID)
		{
			return UnlockSkill(Node);
		}
	}

	return false;
}