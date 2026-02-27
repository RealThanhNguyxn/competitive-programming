class Solution {
public:
    vector<string> restoreIpAddresses(string s) {
        vector<string> result;
        vector<string> current;
        backtrack(s, 0, current, result);
        return result;
    }

private:
    void backtrack(const string &s, int start,
                   vector<string> &current,
                   vector<string> &result) {
        // If we have 4 parts and we're at the end → valid
        if (current.size() == 4) {
            if (start == s.size()) {
                string ip = current[0];
                for (int i = 1; i < 4; i++) {
                    ip += "." + current[i];
                }
                result.push_back(ip);
            }
            return;
        }

        // Try taking 1 to 3 digits
        for (int len = 1; len <= 3; len++) {
            if (start + len > (int)s.size()) break;

            string part = s.substr(start, len);

            // Leading zero check
            if (part.size() > 1 && part[0] == '0') continue;

            // Value check
            int val = stoi(part);
            if (val > 255) continue;

            // Choose
            current.push_back(part);
            // Recurse
            backtrack(s, start + len, current, result);
            // Unchoose
            current.pop_back();
        }
    }
};
