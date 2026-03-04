class Solution {
public:
    vector<vector<int>> resultGrid(vector<vector<int>>& image, int threshold) {
        int n = image.size(), m = image[0].size();
        
        vector<vector<int>> res(n,vector<int>(m,0)), count (n,vector<int>(m,0));
        vector<int> di = {0,0,1,-1};
        vector<int> dj = {1,-1,0,0};
        
        for (int i = 0; i <= n-3; i++) {
            for (int j = 0; j <= m-3; j++) {
                int curr = 0;
                bool flag = true;
                for (int nx = i; nx <= i+2; nx++) {
                    for (int ny = j; ny <= j+2; ny++) {
                        curr += image[nx][ny];
                        for (int k = 0; k < 4; k++) {
                            int dx = nx+di[k], dy = ny+dj[k];
                            if (dx >= i && dx <= i+2 && dy >= j && dy <= j+2) {
                                if (abs(image[dx][dy]-image[nx][ny]) > threshold) flag = false;
                            }
                        }
                    }
                }
                if (!flag) continue;
                curr /= 9;
                for (int dx = 0; dx < 3; dx++) {
                    for (int dy = 0; dy < 3; dy++) {
                        count[i+dx][j+dy]++;
                        res[i+dx][j+dy] += curr;
                    }
                }
            }
        }
        
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (count[i][j] == 0) res[i][j] = image[i][j];
                else res[i][j] /= count[i][j];
            }
        }
        
        return res;
    }
};
