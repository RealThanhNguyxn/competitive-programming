#include <vector>
#include <string>

using namespace std;

class Solution {
private:
    void backtrack(vector<string>& result, string& current_string, int open_count, int close_count, int max_pairs) {
        // Base case: if the string length reaches 2 * max_pairs, it's a valid well-formed combination
        if (current_string.length() == max_pairs * 2) {
            result.push_back(current_string);
            return;
        }

        // Decision 1: Add an open parenthesis if we haven't reached the limit
        if (open_count < max_pairs) {
            current_string.push_back('(');
            backtrack(result, current_string, open_count + 1, close_count, max_pairs);
            current_string.pop_back(); // Revert the choice (backtrack)
        }

        // Decision 2: Add a close parenthesis only if it balances an existing open parenthesis
        if (close_count < open_count) {
            current_string.push_back(')');
            backtrack(result, current_string, open_count, close_count + 1, max_pairs);
            current_string.pop_back(); // Revert the choice (backtrack)
        }
    }

public:
    vector<string> generateParenthesis(int n) {
        vector<string> result;
        string current_string = "";
        
        // Start the backtracking process with empty string and 0 counts
        backtrack(result, current_string, 0, 0, n);
        
        return result;
    }
};
