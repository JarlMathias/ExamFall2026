#pragma once

#include "CoreMinimal.h"
#include "Item.h"

using FItemComparator = bool (*)(const FItem&, const FItem&);

int32 PartitionArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator);

void QuickSortArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator);

// Sorting comparators
bool SortByCostValue(const FItem& A, const FItem& B);
bool SortByBaseSellValue(const FItem& A, const FItem& B);
bool SortByAmount(const FItem& A, const FItem& B);