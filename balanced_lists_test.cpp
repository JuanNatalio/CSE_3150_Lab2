#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "include/doctest.h"
#include "balanced_lists.h"

#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <cmath>
#include <algorithm>

using namespace std;

TEST_CASE("Fisher-Yates Shuffle Tests") {
    SUBCASE("Array length is preserved after shuffle") {
        vector<int> arr = {1, 1, -1, -1};
        int originalSize = arr.size();
        fisherYatesShuffle(arr);
        CHECK(arr.size() == originalSize);
    }

    SUBCASE("Elements are preserved after shuffle") {
        vector<int> arr = {1, 1, 1, -1, -1, -1};
        vector<int> sorted_original(arr);
        sort(sorted_original.begin(), sorted_original.end());
        
        fisherYatesShuffle(arr);
        
        vector<int> sorted_shuffled(arr);
        sort(sorted_shuffled.begin(), sorted_shuffled.end());
        
        CHECK(sorted_original == sorted_shuffled);
    }
}

TEST_CASE("Well-Balanced Sequence Detection Tests") {
    SUBCASE("Simple well-balanced sequence: ()") {
        vector<int> arr = {1, -1};
        CHECK(isWellBalanced(arr));
    }

    SUBCASE("Nested well-balanced sequence: (())") {
        vector<int> arr = {1, 1, -1, -1};
        CHECK(isWellBalanced(arr));
    }

    SUBCASE("Multiple pairs well-balanced sequence: ()()") {
        vector<int> arr = {1, -1, 1, -1};
        CHECK(isWellBalanced(arr));
    }

    SUBCASE("Not well-balanced: starts with close paren") {
        vector<int> arr = {-1, 1};
        CHECK(!isWellBalanced(arr));
    }


    SUBCASE("Not well-balanced: more closes than opens") {
        vector<int> arr = {1, -1, -1};
        CHECK(!isWellBalanced(arr));
    }

    SUBCASE("Complex well-balanced: (()()) ") {
        vector<int> arr = {1, 1, -1, 1, -1, -1};
        CHECK(isWellBalanced(arr));
    }
}

TEST_CASE("Prefix Sums Tests") {
    SUBCASE("Prefix sums calculation for ()") {
        vector<int> arr = {1, -1};
        vector<int> expected = {1, 0};
        vector<int> result = getPrefixSums(arr);
        CHECK(result == expected);
    }

    SUBCASE("Prefix sums calculation for (())") {
        vector<int> arr = {1, 1, -1, -1};
        vector<int> expected = {1, 2, 1, 0};
        vector<int> result = getPrefixSums(arr);
        CHECK(result == expected);
    }
}

TEST_CASE("Both Negative and Positive Prefix Sums Tests") {
    SUBCASE("Sequence with both negative and positive prefix sums") {
        vector<int> arr = {1, -1, -1, 1};
        CHECK(hasBothNegativeAndPositivePrefixSums(arr));
    }

    SUBCASE("Sequence with only positive prefix sums: (") {
        vector<int> arr = {1};
        CHECK(!hasBothNegativeAndPositivePrefixSums(arr));
    }
}

TEST_CASE("Array Composition Tests") {
    SUBCASE("Count correct composition for n=3") {
        vector<int> arr(6);
        for (int i = 0; i < 3; i++) arr[i] = 1;
        for (int i = 3; i < 6; i++) arr[i] = -1;
        
        pair<int, int> result = countOnesAndNegOnes(arr);
        CHECK(result.first == 3);
        CHECK(result.second == 3);
    }

    SUBCASE("Composition preserved after shuffle") {
        vector<int> arr(6);
        for (int i = 0; i < 3; i++) arr[i] = 1;
        for (int i = 3; i < 6; i++) arr[i] = -1;
        
        fisherYatesShuffle(arr);
        
        pair<int, int> result = countOnesAndNegOnes(arr);
        CHECK(result.first == 3);
        CHECK(result.second == 3);
    }
}

TEST_CASE("Simulation: Ratio of well-balanced lists") {
    srand(time(0));
    vector<int> nValues = {3, 4, 5, 6, 7};

    for (int n : nValues) {
        int totalSimulations = 10000;
        int wellBalancedCount = 0;

        for (int trial = 0; trial < totalSimulations; trial++) {
            vector<int> arr(2 * n);
            for (int i = 0; i < n; i++) arr[i] = 1;
            for (int i = n; i < 2 * n; i++) arr[i] = -1;

            fisherYatesShuffle(arr);

            if (isWellBalanced(arr)) {
                wellBalancedCount++;
            }
        }

        double proportion = (double)wellBalancedCount / totalSimulations;
        double theoretical = 1.0 / (n + 1.0);

        cout << "\nn=" << n
             << " | well-balanced: " << wellBalancedCount
             << " / " << totalSimulations
             << " | ratio: " << fixed << setprecision(4) << proportion
             << " | theoretical: " << theoretical
             << " | error: " << abs(proportion - theoretical) * 100 << "%" << endl;

        CHECK(abs(proportion - theoretical) < 0.03);
    }
}


