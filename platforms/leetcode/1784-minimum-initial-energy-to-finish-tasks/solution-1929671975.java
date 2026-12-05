class Solution {
    public int minimumEffort(int[][] tasks) {
        PriorityQueue<int[]> maxHeap = new PriorityQueue<>((a, b) -> (b[1] - b[0]) - (a[1] - a[0]));
        
        long min = 0;
        long max = 0;
        
        for (int[] t : tasks) {
            maxHeap.add(t);
            min += t[0]; // the result can not be smaller than min
            max += t[1]; // the result can not be greater than max
        }
		
		// BST  - Binary search tree
        while (min < max) {
            long mid = (max + min) / 2;
            PriorityQueue<int[]> new_pq = new PriorityQueue(maxHeap);
                
            if (isValid(new_pq, mid)) {
                max = mid;
            } else {
                min = mid + 1;
            }
        } 
        
        return (int)min;
    }
    
    public boolean isValid(PriorityQueue<int[]> maxHeap, long mid) {
        while (!maxHeap.isEmpty()) {
            int[] top = maxHeap.poll(); 
            
            if (mid < top[1])
                return false;
            mid -= top[0];
        }
        return true;
    }
}
