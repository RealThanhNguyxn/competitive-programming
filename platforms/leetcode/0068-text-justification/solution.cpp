class Solution {
public:
    vector<string> fullJustify(vector<string>& words, int maxWidth) {
        vector<string>ans;
        int n=words.size();
        ans.push_back(words[0]);
        for(int i=1;i<n;i++){
            if(ans.back().length()+words[i].length()<maxWidth){
                ans.back()+=" "+words[i];
            }
            else{
                ans.push_back(words[i]);
            }
        }
        n=ans.size();
        for(int i=0;i<n-1;i++){
            int j=0;
            int cnt=0;
            while(ans[i].length()<maxWidth){
                cnt++;
                if(cnt>=1000)break;
                while(j<ans[i].length() && ans[i][j]!=' ')j++;
                if(j==ans[i].length()){
                    j=0;
                    continue;
                }
                ans[i].insert(ans[i].begin()+j,' ');
                while(ans[i][j]==' ')j=(j+1)%ans[i].length();
                
            }

        }
        for(int i=0;i<n;i++){
            while(ans[i].length()<maxWidth){
                ans[i].push_back(' ');
            }
        }
        return ans;
    }
};
