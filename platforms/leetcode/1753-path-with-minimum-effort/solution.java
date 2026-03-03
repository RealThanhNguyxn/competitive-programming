class Solution {
    public int minimumEffortPath(int[][] height) {
        int m = height.length;
        int n = height[0].length;
        List<int[]> edges = new ArrayList<>();
        for(int i = 0; i < m; i++){
            for(int j = 0; j < n; j++){
                if(i > 0){
                    edges.add(new int[]{Math.abs(height[i][j] - height[i - 1][j]), i * n + j, (i - 1) * n + j});
                }
                if(j > 0){
                    edges.add(new int[]{Math.abs(height[i][j] - height[i][j - 1]), i * n + j, i * n + j - 1});
                }
            }
        }
        Collections.sort(edges, (a, b) -> a[0] - b[0]);
        int[] parent = new int[m * n];
        for(int i = 0; i < m * n ; i++){
            parent[i] = i;
        }
        for(int[] edge : edges){
            union(edge[1], edge[2], parent);
            if(find(0, parent) == find(m * n - 1, parent)){
                return edge[0];
            }
        }
        return 0;
    }
    private int find(int x, int[] parent){
        if(parent[x] == x){
            return x;
        }
        return parent[x] = find(parent[x], parent);
    }
    private void union(int x, int y, int[] parent){
        int px = find(x, parent);
        int py = find(y, parent);
        if(px == py){
            return;
        }
        parent[py] = px;
        return;
    }
}
