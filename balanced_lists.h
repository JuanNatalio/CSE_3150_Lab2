#ifndef BALANCED_LISTS_H
#define BALANCED_LISTS_H

#include <vector>
#include <utility>

void fisherYatesShuffle(std::vector<int>& arr);

bool isWellBalanced(const std::vector<int>& arr);

std::vector<int> getPrefixSums(const std::vector<int>& arr);

bool hasBothNegativeAndPositivePrefixSums(const std::vector<int>& arr);

std::pair<int, int> countOnesAndNegOnes(const std::vector<int>& arr);

void printSequence(const std::vector<int>& arr);

void printPrefixSums(const std::vector<int>& arr);

#endif // BALANCED_LISTS_H
