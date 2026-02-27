class Solution {
public:
    string getHappyString(int n, int k) {
        // Total happy strings = 3 * 2^(n-1)
        int total = 3 * (1 << (n - 1));
        if (k > total) return "";

        string curr;
        string answer;
        int count = 0;

        dfs(n, k, curr, answer, count);
        return answer;
    }

private:
    void dfs(int n, int k, string &curr, string &answer, int &count) {
        if (!answer.empty()) return;  // stop if found

        if (curr.size() == n) {
            count++;
            if (count == k) {
                answer = curr;
            }
            return;
        }

        for (char c : {'a','b','c'}) {
            if (!curr.empty() && curr.back() == c) continue;

            curr.push_back(c);
            dfs(n, k, curr, answer, count);
            curr.pop_back();

            if (!answer.empty()) return;  // early stop
        }
    }
};
