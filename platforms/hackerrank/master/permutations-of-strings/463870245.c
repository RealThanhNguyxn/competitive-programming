#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int next_permutation(int n, char **s)
{
    /**
    * Complete this method
    * Return 0 when there is no next permutation and 1 otherwise
    * Modify array s to its next permutation
    */
    int k = -1;
    
    // Step 1: Find the largest index k such that s[k] < s[k + 1]
    for (int i = 0; i < n - 1; i++) {
        if (strcmp(s[i], s[i + 1]) < 0) {
            k = i;
        }
    }
    
    // If no such index exists, we are at the last permutation
    if (k == -1) {
        return 0;
    }
    
    int l = -1;
    
    // Step 2: Find the largest index l greater than k such that s[k] < s[l]
    for (int i = k + 1; i < n; i++) {
        if (strcmp(s[k], s[i]) < 0) {
            l = i;
        }
    }
    
    // Step 3: Swap the elements at indices k and l
    char *temp = s[k];
    s[k] = s[l];
    s[l] = temp;
    
    // Step 4: Reverse the sequence from index k + 1 to the end
    int left = k + 1;
    int right = n - 1;
    while (left < right) {
        temp = s[left];
        s[left] = s[right];
        s[right] = temp;
        left++;
        right--;
    }
    
    return 1;
}
