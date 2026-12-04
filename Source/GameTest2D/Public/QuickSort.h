/** @file QuickSort.h
 * @brief Generic quicksort for TArray<FItem> with selectable item comparators. */

#pragma once

#include "CoreMinimal.h"
#include "Item.h"

/** @brief Comparison function: returns true if A should be ordered before B. */
using FItemComparator = bool (*)(const FItem&, const FItem&);

/** @brief Lomuto partition of Array[Low..High] around the last element as pivot.
 * Elements for which Comparator(element, pivot) is true are moved before the pivot.
 * @param Array Array to partition in place.
 * @param Low First index of the range.
 * @param High Last index of the range (pivot position).
 * @param Comparator Ordering function.
 * @return Final index of the pivot. */
int32 PartitionArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator);

/** @brief Recursively sorts Array[Low..High] in place using quicksort (not stable).
 * @param Array Array to sort.
 * @param Low First index of the range.
 * @param High Last index of the range (inclusive), e.g. Array.Num() - 1.
 * @param Comparator Ordering function. */
void QuickSortArray(TArray<FItem>& Array, int32 Low, int32 High, FItemComparator Comparator);

/** @name Sorting comparators
 * Ascending comparators for use with QuickSortArray(). */
///@{
/** @brief Orders items by ItemData->CostValue, ascending. */
bool SortByCostValue(const FItem& A, const FItem& B);
/** @brief Orders items by ItemData->BaseSellValue, ascending. */
bool SortByBaseSellValue(const FItem& A, const FItem& B);
/** @brief Orders items by Amount, ascending. */
bool SortByAmount(const FItem& A, const FItem& B);
///@}