#include "balanced_lists.h"
#include <iostream>
#include <cstdlib>
#include <vector>

using namespace std;

void fisherYatesShuffle(vector<int>& arr) {
    int n = arr.size();
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        int temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

bool isWellBalanced(const vector<int>& arr) {
    int prefixSum = 0;
    for (int val : arr) {
        prefixSum += val;
        if (prefixSum < 0) {
            return false;
        }
    }
    return prefixSum == 0;
}

vector<int> getPrefixSums(const vector<int>& arr) {
    vector<int> prefixSums;
    int sum = 0;
    for (int val : arr) {
        sum += val;
        prefixSums.push_back(sum);
    }
    return prefixSums;
}

bool hasBothNegativeAndPositivePrefixSums(const vector<int>& arr) {
    int prefixSum = 0;
    bool hasNegative = false;
    bool hasPositive = false;
    for (int val : arr) {
        prefixSum += val;
        if (prefixSum < 0) hasNegative = true;
        if (prefixSum > 0) hasPositive = true;
    }
    return hasNegative && hasPositive;
}

pair<int, int> countOnesAndNegOnes(const vector<int>& arr) {
    int ones = 0, negOnes = 0;
    for (int val : arr) {
        if (val == 1) ones++;
        else if (val == -1) negOnes++;
    }
    return {ones, negOnes};
}

void printSequence(const vector<int>& arr) {
    cout << "Sequence: ";
    for (int val : arr) {
        cout << (val == 1 ? "(" : ")");
    }
    cout << endl;
}

void printPrefixSums(const vector<int>& arr) {
    int prefixSum = 0;
    cout << "Prefix sums: ";
    for (int val : arr) {
        prefixSum += val;
        cout << prefixSum << " ";
    }
    cout << endl;
}
