class Solution {
    public:
    vector<string> stringSequence(string target) {
    vector<string> result;
    string current;
    for (char targetChar : target) {
    current.push_back('a');
    result.push_back(current);
    while (current.back() != targetChar) {
    ++current.back();
    result.push_back(current);
    }
    }
    return result;
    }
    };
