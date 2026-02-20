#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>
#include <ctype.h>

int main() {
    // The problem states the string length can be up to 1000
    char s[1001];
    int frequency[10] = {0}; // Initialize all counts to 0
    
    // Read the input string
    scanf("%s", s);
    
    // Iterate through the string until the null terminator
    for (int i = 0; s[i] != '\0'; i++) {
        // Check if the current character is a digit
        if (s[i] >= '0' && s[i] <= '9') {
            // Map the character to an index (e.g., '5' - '0' = 5)
            frequency[s[i] - '0']++;
        }
    }
    
    // Print the frequencies separated by spaces
    for (int i = 0; i < 10; i++) {
        printf("%d ", frequency[i]);
    }
    
    return 0;
}
