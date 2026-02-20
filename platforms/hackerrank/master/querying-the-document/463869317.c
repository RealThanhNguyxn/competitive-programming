

// The queries use 1-based indexing, so we subtract 1 to convert them to 0-based array indices.
char* kth_word_in_mth_sentence_of_nth_paragraph(char**** document, int k, int m, int n) {
    return document[n - 1][m - 1][k - 1];
}

char** kth_sentence_in_mth_paragraph(char**** document, int k, int m) { 
    return document[m - 1][k - 1];
}

char*** kth_paragraph(char**** document, int k) {
    return document[k - 1];
}

char**** get_document(char* text) {
    // Initialize our document structure
    char**** doc = (char****)malloc(sizeof(char***));
    doc[0] = (char***)malloc(sizeof(char**));
    doc[0][0] = (char**)malloc(sizeof(char*));
    
    int p = 0, s = 0, w = 0;
    char* start = text;
    
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            text[i] = '\0'; // Terminate the current word
            doc[p][s][w] = start;
            w++;
            doc[p][s] = (char**)realloc(doc[p][s], (w + 1) * sizeof(char*));
            start = text + i + 1; // Point to the start of the next word
        } 
        else if (text[i] == '.') {
            text[i] = '\0'; // Terminate the current word
            doc[p][s][w] = start;
            s++;
            w = 0; // Reset word count for the new sentence
            doc[p] = (char***)realloc(doc[p], (s + 1) * sizeof(char**));
            doc[p][s] = (char**)malloc(sizeof(char*));
            start = text + i + 1; // Point to the start of the next sentence
        } 
        else if (text[i] == '\n') {
            p++;
            s = 0; // Reset sentence count for the new paragraph
            w = 0; 
            doc = (char****)realloc(doc, (p + 1) * sizeof(char***));
            doc[p] = (char***)malloc(sizeof(char**));
            doc[p][0] = (char**)malloc(sizeof(char*));
            start = text + i + 1; // Point to the start of the next paragraph
        }
    }
    return doc;
}

