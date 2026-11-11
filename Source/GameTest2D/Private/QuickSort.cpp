#include "QuickSort.h"

// Sort array around a pivot (higher or lower)
int32 PartitionArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator)
{
	// Sets pivot as the last element
	const FItem& PivotItem = Array[High];

	int32 i = Low - 1;
	
	// Goes through every element and swaps their positions based on whether they are lower/higher than pivot
	for (int32 j = Low; j < High; j++)
	{
		if (Comparator(Array[j], PivotItem))
		{
			i++;
			Array.Swap(i, j);
		}
	}

	// Put the pivot where it is supposed to be
	Array.Swap(i + 1, High);

	return i + 1;
}

// Main function, recursively calls itself until entire array is sorted
void QuickSortArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator)
{
	// Base Case - Checks that array has more than 1 element
	if (Low < High)
	{
		// Sorts array around index and returns index-position
		const int32 PivotIndex =
			PartitionArray(Array, Low, High, Comparator);

		// Calls quicksort for each side of the pivot point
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
