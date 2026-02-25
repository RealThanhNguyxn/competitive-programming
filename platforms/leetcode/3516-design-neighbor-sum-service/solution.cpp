class NeighborSum {
public:
    unordered_map<int,pair<int,int>>mpp;
    vector<vector<int>> mat;
    vector<int>sx={1,0,-1,0};
    vector<int>sy={0,1,0,-1};
    vector<int>dx={1,-1,-1,1};
    vector<int>dy={1,1,-1,-1};

    NeighborSum(vector<vector<int>>& grid) {
        mat=grid;
        int n=grid.size();
        for(int i=0;i<n;i++){
            for(int j=0;j<n;j++){
                mpp[grid[i][j]]={i,j};
            }
        }
    }
    int solveSide(int x,int y,int n){
        int sum=0;
        for(int i=0;i<4;i++){
            int newx=x+sx[i];
            int newy=y+sy[i];
            if(newx>=0 && newy>=0 && newy<n && newx<n){
                sum+=mat[newx][newy];
            }
        }
        return sum;
    }
    int adjacentSum(int value) {
        auto it=mpp[value];
        int x=it.first;
        int y=it.second;
        int n=sqrt(mpp.size());

        return solveSide(x,y,n);
    }
    
    int solveDiagonal(int x,int y,int n){
        int sum=0;
        for(int i=0;i<4;i++){
            int newx=x+dx[i];
            int newy=y+dy[i];
            if(newx>=0 && newy>=0 && newy<n && newx<n){
                sum+=mat[newx][newy];
            }
        }
        return sum;
    }
    int diagonalSum(int value) {
        int n=sqrt(mpp.size());
        auto it=mpp[value];
        int x=it.first;
        int y=it.second;

        return solveDiagonal(x,y,n);
    }
};

/**
 * Your NeighborSum object will be instantiated and called as such:
 * NeighborSum* obj = new NeighborSum(grid);
 * int param_1 = obj->adjacentSum(value);
 * int param_2 = obj->diagonalSum(value);
 */
