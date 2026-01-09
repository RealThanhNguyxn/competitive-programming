#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    vector<string> buildArray(vector<int>& target, int n) {
        vector<string> ops;
        int cur = 1;

        for (int x : target) {
            while (cur < x) {
                ops.push_back("Push");
                ops.push_back("Pop");
                cur++;
            }
            // cur == x
            ops.push_back("Push");
            cur++;
        }
        return ops;
    }
};

