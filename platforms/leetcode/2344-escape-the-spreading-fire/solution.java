class Solution {
    public int maximumMinutes(int[][] grid) {
        if(grid == null || grid.length == 0){
            return -1;
        }

        int m = grid.length;
        int n = grid[0].length;
        int[][] fire = new int[m][n];

        fireBfs(grid, fire);

        if(!personBfs(grid, 0, fire)) {
            return -1;
        }

        int left = 0;
        int right = m * n;
        int ans = -1;

        while(left<= right) {
            int mid = left + (right - left)/2;

            if(personBfs(grid, mid, fire)) {
                ans = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        
        return ans == m * n ? 1000000000 : ans;
    }

    private void fireBfs(int[][] grid, int[][] fire){

        //Spread fire and fill fire array
        int m = grid.length;
        int n = grid[0].length;
        Queue<int[]> queue = new LinkedList<>();
        int[][] dirs = {{0,1}, {0,-1}, {1, 0}, {-1,0}};
        int time = 1;

        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                fire[i][j] = Integer.MAX_VALUE;
            }
        }

        for(int i = 0; i < m; i++) {
            for(int j = 0; j < n; j++) {
                if(grid[i][j] == 1) {
                    queue.offer(new int[]{i,j});
                    fire[i][j] = 0;
                }
            }
        }

        while(!queue.isEmpty()) {
            int size = queue.size();
            for(int i = 0; i < size; i++) {
                int[] cur = queue.poll();

                for(int[] dir : dirs) {
                    int newRow = cur[0] + dir[0];
                    int newCol = cur[1] + dir[1];

                    if(newRow < 0 || newRow >= m || newCol < 0 || newCol >= n 
                        || fire[newRow][newCol] != Integer.MAX_VALUE 
                        || grid[newRow][newCol] == 2) {
                            continue;
                        }

                    fire[newRow][newCol] = time;
                    queue.offer(new int[]{newRow, newCol});
                }
            }
            time++;
        }
    }

    private boolean personBfs(int[][]grid, int time, int[][] fire) {

        if(time >= fire[0][0]) {
            return false;
        }

        int m = grid.length;
        int n = grid[0].length;
        Queue<int[]> queue = new LinkedList<>();
        boolean[][] visited = new boolean[m][n];
        int[][] dirs = {{0,1}, {1,0}, {0,-1}, {-1,0}};

        queue.offer(new int[]{0,0});
        visited[0][0] = true;

        while(!queue.isEmpty()) {
            int size = queue.size();
            for(int i = 0; i < size; i++) {
                int[] cur = queue.poll();

                if(cur[0] == m-1 && cur[1] == n-1) {
                    return true;
                }

                for(int[] dir : dirs) {
                    int newRow = cur[0] + dir[0];
                    int newCol = cur[1] + dir[1];
                    int arrivalTime = time + 1; //since checking for neigbors, so time + 1

                    if(newRow < 0 || newRow >= m || newCol < 0 || newCol >= n 
                        || grid[newRow][newCol] == 2 
                        || visited[newRow][newCol]) {
                            continue;
                    }

                    if(newRow == m-1 && newCol == n-1) {
                        if(arrivalTime > fire[newRow][newCol]) {
                            continue;
                        }   
                    } else {
                        if(arrivalTime >= fire[newRow][newCol]) {
                            continue;
                        }
                    }

                    visited[newRow][newCol] = true;
                    queue.offer(new int[]{newRow, newCol});
                }
            }
            time++;
        }
        return false;
    }
}
