#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    vector<int> exclusiveTime(int n, vector<string>& logs) {
        vector<int> ans(n, 0);
        vector<int> st;
        st.reserve(logs.size());

        int prev = 0;

        for (const string& s : logs) {
            // parse: id:type:time
            int p1 = s.find(':');
            int p2 = s.find(':', p1 + 1);

            int id = stoi(s.substr(0, p1));
            bool isStart = (s[p1 + 1] == 's'); // "start" or "end"
            int t = stoi(s.substr(p2 + 1));

            if (isStart) {
                if (!st.empty()) {
                    ans[st.back()] += t - prev;
                }
                st.push_back(id);
                prev = t;
            } else {
                // end is inclusive
                ans[st.back()] += t - prev + 1;
                st.pop_back();
                prev = t + 1;
            }
        }

        return ans;
    }
};

