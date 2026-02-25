class Solution {
    public int findJudge(int n, int[][] trust) {
         int[] indegree=new int[n+1];  //size:(n+1) bcoz people(1->n) not (0->n-1)
         int[] outdegree=new int[n+1];

         for(int[] t: trust){
            outdegree[t[0]]++;            //ex: (1->3),(2->3) // outdegree: 1,2
            indegree[t[1]]++;             //indegree: 3
         }

         for(int i=1; i<=n; i++){
            if(indegree[i]==n-1 && outdegree[i]==0) return i;
         }

         return -1;
    }
}
