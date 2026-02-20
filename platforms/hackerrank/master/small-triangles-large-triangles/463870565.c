
double calculate_area(triangle t) {
    double p = (t.a + t.b + t.c) / 2.0;
    // We don't strictly need to compute the sqrt to compare areas, 
    // but doing so directly maps to Heron's formula.
    return p * (p - t.a) * (p - t.b) * (p - t.c);
}

// Comparator function for qsort
int compare_triangles(const void *a, const void *b) {
    triangle *t1 = (triangle *)a;
    triangle *t2 = (triangle *)b;
    
    double area1 = calculate_area(*t1);
    double area2 = calculate_area(*t2);
    
    if (area1 < area2) return -1;
    if (area1 > area2) return 1;
    return 0;
}

void sort_by_area(triangle* tr, int n) {
    /**
    * Sort an array a of the length n
    */
    qsort(tr, n, sizeof(triangle), compare_triangles);
}
