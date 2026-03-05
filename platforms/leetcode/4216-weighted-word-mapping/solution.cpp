class Solution {
public:
    string mapWordWeights(vector<string>& words, vector<int>& weights) {
        string ans="";
        for(int i=0;i<words.size();i++){
            string currWord=words[i];
            int currWeightOfWord=0;
            for(int j=0;j<currWord.length();j++){
                int ind=currWord[j]-'a';
                currWeightOfWord+=weights[ind];
            }
            currWeightOfWord%=26;
            currWeightOfWord=25-currWeightOfWord;
            char currChar='a'+currWeightOfWord;
            ans.push_back(currChar);
        }
        return ans;
    }
};
