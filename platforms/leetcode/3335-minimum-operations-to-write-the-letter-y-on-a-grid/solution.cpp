class Solution {
public:
    int minimumOperationsToWriteY(vector<vector<int>>& grid) 
    {
       unordered_map<int , int> iny;
        unordered_map<int , int> rest;
        int n=grid.size();
        int ans=0;
        for(int i=0;i<n;i++)
        {
            for(int j=0;j<n;j++)
            {
                if((i==j && i<=ceil(n/2)) || (i+j == n-1 && j>i) || (i>ceil(n/2) && j== n/2))
                {
                    iny[grid[i][j]]++;
                }
                else
                {
                    rest[grid[i][j]]++;
                }
                
            }
        }

        int totaly= n +n/2;
        int rst = n*n - totaly;
        // cases
        // Y = 0 , rest= 1
        // Y= 0 , rest 2
        // Y= 1 , rest=0
        // Y=1 , rest=2
        // Y=2 , rest=0
        // Y=2 , rest=1

        int temp= n*n;
        for(int i=0 ;i<=2 ;i++)
        {
            for(int j=0 ;j<=2;j++)
            {
                if(i==j)
                {
                    continue;
                }

                temp = min(temp ,totaly-iny[i] +(rst-rest[j]));
                
            }
        }

      return temp;
    }
};
