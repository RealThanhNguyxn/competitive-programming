

// Complete the following function.
int marks_summation(int* marks, int number_of_students, char gender) {
    int sum = 0;
    
    // If gender is 'b', we start at index 0 and increment by 2 (0, 2, 4...)
    // If gender is 'g', we start at index 1 and increment by 2 (1, 3, 5...)
    int start_index = (gender == 'b') ? 0 : 1;
    
    for (int i = start_index; i < number_of_students; i += 2) {
        sum += marks[i];
    }
    
    return sum;
}

