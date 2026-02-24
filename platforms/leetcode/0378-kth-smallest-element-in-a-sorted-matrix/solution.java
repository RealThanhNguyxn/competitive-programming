class Solution {
    public int kthSmallest(int[][] matrix, int k) {
        if (matrix.length==1) return  matrix[0][0];
        int row=matrix.length;
        int col=matrix[0].length;
        int low=matrix[0][0];
        int high=matrix[row-1][col-1];
        int res=-1;

        while(low<=high){
            int guess=low+(high-low)/2;
            if(numberelemnt_present_smaller_than_k(matrix,k,guess,row,col)){
               res=guess;
               high=guess-1;

            }else{
                low=guess+1;
            }
        }
     return res;

    }
    public boolean numberelemnt_present_smaller_than_k(int [][] matrix,int k, int guess,int row, int col){

         int count=0;
         int r=row-1;
        int c=0;
       



         while(r>=0 && c<col){
            int startele=matrix[r][c];
            if(startele<=guess){
                count=count+r+1;
               c++;
            }
             if(startele>guess){
                r--;
            }
         }
         if (count>=k) return true;

         return false;
    }
}
