#include <unordered_set>
using namespace std;

class Solution {
public:
    int maxDistinct(string s) {
        unordered_set<char> used;
        int count = 0;

        for(char ch : s) {
            if(used.find(ch) == used.end()) {
                used.insert(ch);
                count++;
            }
        }

        return count;
    }
};
