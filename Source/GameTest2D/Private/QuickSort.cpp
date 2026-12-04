#include "QuickSort.h"

/** @file QuickSort.cpp
 * @brief Implementation of quicksort and item comparators. */

/** @brief Partitions the range around the last element as pivot and returns the pivot's final index. */
int32 PartitionArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator)
{
	// Sets pivot as the last element
	const FItem& PivotItem = Array[High];

	int32 i = Low - 1;
	
	// Move every element that the comparator orders before the pivot to the front of the range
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

/** @brief Main sort function; recursively sorts each side of the pivot until the whole range is sorted. */
void QuickSortArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator)
{
	// Base case: stop when the range has fewer than 2 elements
	if (Low < High)
	{
		// Partition the range and get the pivot's final index
		const int32 PivotIndex =
			PartitionArray(Array, Low, High, Comparator);

		// Calls quicksort for each side of the pivot point
		QuickSortArray(Array, Low, PivotIndex - 1, Comparator);
		QuickSortArray(Array, PivotIndex + 1, High, Comparator);
	}
}

/** @brief Ascending by ItemData->CostValue. */
bool SortByCostValue(const FItem& A, const FItem& B)
{
	return A.ItemData->CostValue < B.ItemData->CostValue;
}

/** @brief Ascending by ItemData->BaseSellValue. */
bool SortByBaseSellValue(const FItem& A, const FItem& B)
{
	return A.ItemData->BaseSellValue < B.ItemData->BaseSellValue;
}

/** @brief Ascending by Amount. */
bool SortByAmount(const FItem& A, const FItem& B)
{
	return A.Amount < B.Amount;
}
