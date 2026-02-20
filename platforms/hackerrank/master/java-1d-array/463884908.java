import java.util.*;

public class Solution {

    public static boolean canWin(int leap, int[] game) {
        // Start the recursive DFS from index 0
        return isSolvable(leap, game, 0);
    }
    
    private static boolean isSolvable(int leap, int[] game, int i) {
        // Base Case 1: If we have reached or passed the end of the array, we win.
        if (i >= game.length) {
            return true;
        }
        
        // Base Case 2: If we step out of bounds backwards, or step on a '1' (or an already visited cell)
        if (i < 0 || game[i] == 1) {
            return false;
        }
        
        // Mark the current index as visited by setting it to 1
        // This prevents infinite loops (e.g., jumping back and forth)
        game[i] = 1; 
        
        // Recursive Cases: Try jumping, stepping forward, and stepping backward.
        // The || (OR) operator will return true if ANY of these paths lead to a win.
        return isSolvable(leap, game, i + leap) || 
               isSolvable(leap, game, i + 1) || 
               isSolvable(leap, game, i - 1);
    }

    public static void main(String[] args) {
        Scanner scan = new Scanner(System.in);
        int q = scan.nextInt();
        while (q-- > 0) {
            int n = scan.nextInt();
            int leap = scan.nextInt();
            
            int[] game = new int[n];
            for (int i = 0; i < n; i++) {
                game[i] = scan.nextInt();
            }

            System.out.println( (canWin(leap, game)) ? "YES" : "NO" );
        }
        scan.close();
    }
}
