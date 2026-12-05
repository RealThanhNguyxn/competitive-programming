#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

int main() 
{
    int n;
    scanf("%d", &n);
    
    // The grid dimensions are (2n - 1) x (2n - 1)
    int len = 2 * n - 1;
    
    for (int i = 0; i < len; i++) {
        for (int j = 0; j < len; j++) {
            // Find the minimum distance to the top, bottom, left, and right edges
            int min_i = i < (len - 1 - i) ? i : (len - 1 - i);
            int min_j = j < (len - 1 - j) ? j : (len - 1 - j);
            int min_dist = min_i < min_j ? min_i : min_j;
            
            // The value to print is n minus that minimum distance
            printf("%d ", n - min_dist);
        }
        printf("\n");
    }
    
    return 0;
}
