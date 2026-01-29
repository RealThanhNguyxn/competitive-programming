class Solution {

    int[] parent ;
    int[] depth ;
    boolean[] visited ;
    List<Integer>[] tree ;
    long[] cnt ;

    public int minimumTotalPrice(int n, int[][] edges, int[] price, int[][] trips) {

        tree = new ArrayList[n] ;
        for(int i = 0 ; i < n ; i ++) tree[i] = new ArrayList<>() ;

        for(int[] e : edges)
        {
            tree[e[0]].add(e[1]) ;
            tree[e[1]].add(e[0]) ;
        }

        parent = new int[n] ;
        depth = new int[n] ;
        visited = new boolean[n] ;
        cnt = new long[n] ;

        dfsLCA(0, -1, 0) ;

        for(int[] trip : trips)
        {
            int u = trip[0] ;
            int v = trip[1] ;
            int p = lca(u, v) ;

            cnt[u]++ ;
            cnt[v]++ ;
            cnt[p]-- ;
            if(parent[p] != -1) cnt[parent[p]]-- ;
        }

        accumulate(0, -1) ;

        long[] dpTake = new long[n] ;
        long[] dpNotTake = new long[n] ;

        dfsDP(0, -1, price, dpTake, dpNotTake) ;

        return (int)Math.min(dpTake[0], dpNotTake[0]) ;
    }

    void dfsLCA(int u, int p, int d)
    {
        parent[u] = p ;
        depth[u] = d ;

        for(int v : tree[u])
        {
            if(v == p) continue ;
            dfsLCA(v, u, d + 1) ;
        }
    }

    int lca(int u, int v)
    {
        while(depth[u] > depth[v]) u = parent[u] ;
        while(depth[v] > depth[u]) v = parent[v] ;

        while(u != v)
        {
            u = parent[u] ;
            v = parent[v] ;
        }

        return u ;
    }

    long accumulate(int u, int p)
    {
        for(int v : tree[u])
        {
            if(v == p) continue ;
            cnt[u] += accumulate(v, u) ;
        }
        return cnt[u] ;
    }

    void dfsDP(int u, int p, int[] price, long[] dpTake, long[] dpNotTake)
    {
        dpTake[u] = cnt[u] * (price[u] / 2L) ;
        dpNotTake[u] = cnt[u] * price[u] ;

        for(int v : tree[u])
        {
            if(v == p) continue ;

            dfsDP(v, u, price, dpTake, dpNotTake) ;

            dpTake[u] += dpNotTake[v] ;
            dpNotTake[u] += Math.min(dpTake[v], dpNotTake[v]) ;
        }
    }
}
