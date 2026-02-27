class Solution {
public:
bool checkXMatrix(vector<vector<int>>& mat) {
    int n = mat.size();

    for(int i = 0; i < n; i++){
        for(int j = 0; j < n; j++){
            bool isDiagonal = (i == j || i + j == n - 1);

            if(isDiagonal && mat[i][j] == 0) return false; // diagonal must be non-zero
            if(!isDiagonal && mat[i][j] != 0) return false; // non-diagonal must be zero
        }
    }
    return true;
}
};
