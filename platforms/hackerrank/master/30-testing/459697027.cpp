#include <algorithm>
#include <cassert>
#include <iostream>
#include <set>
#include <stdexcept>
#include <vector>

using namespace std;

int minimum_index(vector<int> seq) {
    if (seq.empty()) {
        throw invalid_argument("Cannot get the minimum value index from an empty sequence");
    }
    int min_idx = 0;
    for (int i = 1; i < (int)seq.size(); i++) {
        if (seq[i] < seq[min_idx]) min_idx = i;
    }
    return min_idx;
}

class TestDataEmptyArray {
public:
    static vector<int> get_array() {
        return {};
    }
};

class TestDataUniqueValues {
public:
    static vector<int> get_array() {
        return {3, 1, 2}; // all unique, size >= 2
    }

    static int get_expected_result() {
        return 1; // value 1 is minimum at index 1
    }
};

class TestDataExactlyTwoDifferentMinimums {
public:
    static vector<int> get_array() {
        return {2, 1, 3, 1}; // minimum (1) occurs exactly twice: idx 1 and 3
    }

    static int get_expected_result() {
        return 1; // smallest index of minimum
    }
};

void TestWithEmptyArray() {
    try {
        auto seq = TestDataEmptyArray::get_array();
        (void)minimum_index(seq);
    } catch (invalid_argument&) {
        return;
    }
    assert(false);
}

void TestWithUniqueValues() {
    auto seq = TestDataUniqueValues::get_array();
    assert(seq.size() >= 2);
    assert(set<int>(seq.begin(), seq.end()).size() == seq.size());

    auto expected_result = TestDataUniqueValues::get_expected_result();
    auto result = minimum_index(seq);
    assert(result == expected_result);
}

void TestWithExactlyTwoDifferentMinimums() {
    auto seq = TestDataExactlyTwoDifferentMinimums::get_array();
    assert(seq.size() >= 2);

    auto tmp = seq;
    sort(tmp.begin(), tmp.end());
    assert(tmp[0] == tmp[1] && (tmp.size() == 2 || tmp[1] < tmp[2]));

    auto expected_result = TestDataExactlyTwoDifferentMinimums::get_expected_result();
    auto result = minimum_index(seq);
    assert(result == expected_result);
}

int main() {
    TestWithEmptyArray();
    TestWithUniqueValues();
    TestWithExactlyTwoDifferentMinimums();
    cout << "OK\n";
    return 0;
}
