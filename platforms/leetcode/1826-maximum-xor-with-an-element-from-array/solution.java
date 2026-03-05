class Node{
    Node links[]=new Node[2];
    public Node(){

    }
    public boolean containsKey(int ind){
        return (links[ind]!=null);
    }
    public Node get(int ind){
        return links[ind];
    }
    public void put(int ind,Node node){
        links[ind]=node;
    }
}
class Trie{
    public static Node root;
    public Trie(){
        root=new Node();
    }
    public static void insert(int num){
        Node node=root;
        for(int i=31;i>=0;i--){
            int bit=(num>>i)&1;
            if(!node.containsKey(bit)){
                node.put(bit,new Node());
            }
            node=node.get(bit);
        }
    }
    public static int getMax(int num){
        Node node=root;
        int maxNum=0;
        for(int i=31;i>=0;i--){
            int bit=(num>>i)&1;
            if(node.containsKey(1-bit)){
                maxNum=maxNum|(1<<i);
                node=node.get(1-bit);
            }
            else{
                node=node.get(bit);
            }
        }
        return maxNum;
    }
}
class Solution {
    public int[] maximizeXor(int[] nums, int[][] queries) {
        Arrays.sort(nums);
        List<Integer> res=new ArrayList<>(Collections.nCopies(queries.length,0));
        List<int[]> offlineQueries=new ArrayList<>();
        int index=0;
        for(int[] arr:queries){
            offlineQueries.add(new int[]{arr[1],arr[0],index++});
        }
        Collections.sort(offlineQueries,Comparator.comparingInt(a->a[0]));
        int i=0;
        int n=nums.length;
        Trie trie=new Trie();
        for(int[] it:offlineQueries){
            while(i<n&&nums[i]<=it[0]){
                trie.insert(nums[i]);
                i++;
            }
            if(i!=0){
                res.set(it[2],trie.getMax(it[1]));
            }
            else{
                res.set(it[2],-1);
            }
        }
        int idx=0;
        int arr1[]=new int[res.size()];
        for(int j=0;j<res.size();j++){
            arr1[idx++]=res.get(j);
        }
        return arr1;
        
    }
}
