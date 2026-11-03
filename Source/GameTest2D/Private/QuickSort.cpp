#include "QuickSort.h"

int32 PartitionArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator)
{
	const FItem& PivotItem = Array[High];

	int32 i = Low - 1;

	for (int32 j = Low; j < High; j++)
	{
		if (Comparator(Array[j], PivotItem))
		{
			i++;
			Array.Swap(i, j);
		}
	}

	Array.Swap(i + 1, High);

	return i + 1;
}

void QuickSortArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator)
{
	if (Low < High)
	{
		const int32 PivotIndex =
			PartitionArray(Array, Low, High, Comparator);

		QuickSortArray(Array, Low, PivotIndex - 1, Comparator);
		QuickSortArray(Array, PivotIndex + 1, High, Comparator);
	}
}

// Sort by CostValue (ascending)
bool SortByCostValue(const FItem& A, const FItem& B)
{
	return A.ItemData->CostValue < B.ItemData->CostValue;
}

// Sort by BaseSellValue (ascending)
bool SortByBaseSellValue(const FItem& A, const FItem& B)
{
	return A.ItemData->BaseSellValue < B.ItemData->BaseSellValue;
}

// Sort by Amount (ascending)
bool SortByAmount(const FItem& A, const FItem& B)
{
	return A.Amount < B.Amount;
}
