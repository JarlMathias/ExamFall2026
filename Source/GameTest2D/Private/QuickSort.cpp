#include "QuickSort.h"

int32 PartitianArray(TArray<FItem>& Array, int32 Low, int32 High)
{
	return 0;
}

void QuickSortArray(TArray<FItem>& Array, int32 Low, int32 High)
{
	if (Low < High)
	{
		int32 pivot = PartitianArray(Array, Low, High);
		
		QuickSortArray(Array, Low, pivot - 1);
		QuickSortArray(Array, pivot + 1, High);
	}
	return;
}
