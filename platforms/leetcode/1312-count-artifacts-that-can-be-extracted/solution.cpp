class Solution {
public:
    int digArtifacts(int n, vector<vector<int>>& artifacts, vector<vector<int>>& dig) {
        vector<vector<int>> grid(n, vector<int>(n, 0));
        for(auto& digPoints : dig) grid[digPoints[0]][digPoints[1]] = 1; 
        vector<vector<int>> prefixSum(n + 1, vector<int>(n + 1, 0));
        for(int i = 0; i < n; i++){
            for(int j = 0; j < n; j++){
                prefixSum[i + 1][j + 1] = prefixSum[i][j + 1]    +prefixSum[i + 1][j]-prefixSum[i][j]+grid[i][j];     
            }
        }
        int count = 0;
        for(auto& artifact : artifacts){
            int r1=artifact[0],c1=artifact[1],r2=artifact[2],c2=artifact[3]; 
            int requiredArea=(r2-r1 + 1)*(c2-c1+1);
            int dugArea = prefixSum[r2+1][c2+1] 
                        - prefixSum[r1][c2+1] 
                        - prefixSum[r2+1][c1] 
                        + prefixSum[r1][c1];   
            if(dugArea==requiredArea)count++;
        }
        return count;
    }
};
