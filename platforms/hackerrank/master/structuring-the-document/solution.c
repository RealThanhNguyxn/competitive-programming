
struct document get_document(char* text) {
    struct document doc;
    doc.paragraph_count = 1;
    doc.data = (struct paragraph*)malloc(sizeof(struct paragraph));
    doc.data[0].sentence_count = 0;
    doc.data[0].data = NULL;
    
    // Initialize the very first sentence
    doc.data[0].sentence_count = 1;
    doc.data[0].data = (struct sentence*)malloc(sizeof(struct sentence));
    doc.data[0].data[0].word_count = 0;
    doc.data[0].data[0].data = NULL;
    
    int p = 0; // current paragraph index
    int s = 0; // current sentence index
    int w = 0; // current word index
    
    char *start = text;
    for (int i = 0; text[i] != '\0'; i++) {
        if (text[i] == ' ') {
            text[i] = '\0'; // Terminate word
            doc.data[p].data[s].data = (struct word*)realloc(doc.data[p].data[s].data, (w + 1) * sizeof(struct word));
            doc.data[p].data[s].data[w].data = start;
            doc.data[p].data[s].word_count = w + 1;
            w++;
            start = text + i + 1; // Point to start of next word
        } 
        else if (text[i] == '.') {
            text[i] = '\0'; // Terminate word (end of sentence)
            doc.data[p].data[s].data = (struct word*)realloc(doc.data[p].data[s].data, (w + 1) * sizeof(struct word));
            doc.data[p].data[s].data[w].data = start;
            doc.data[p].data[s].word_count = w + 1;
            s++;
            w = 0; // Reset word count for next sentence
            start = text + i + 1;
            
            // If the next character exists and is not a newline, prep the next sentence
            if (text[i + 1] != '\0' && text[i + 1] != '\n') {
                doc.data[p].data = (struct sentence*)realloc(doc.data[p].data, (s + 1) * sizeof(struct sentence));
                doc.data[p].data[s].word_count = 0;
                doc.data[p].data[s].data = NULL;
                doc.data[p].sentence_count = s + 1;
            }
        } 
        else if (text[i] == '\n') {
            p++;
            s = 0; // Reset sentence count for next paragraph
            w = 0;
            start = text + i + 1;
            
            // Prep the next paragraph
            doc.data = (struct paragraph*)realloc(doc.data, (p + 1) * sizeof(struct paragraph));
            doc.data[p].sentence_count = 1;
            doc.data[p].data = (struct sentence*)malloc(sizeof(struct sentence));
            doc.data[p].data[0].word_count = 0;
            doc.data[p].data[0].data = NULL;
            doc.paragraph_count = p + 1;
        }
    }
    return doc;
}

// Subtraction is used below because queries are 1-based, but our arrays are 0-based.
struct word kth_word_in_mth_sentence_of_nth_paragraph(struct document Doc, int k, int m, int n) {
    return Doc.data[n - 1].data[m - 1].data[k - 1];
}

struct sentence kth_sentence_in_mth_paragraph(struct document Doc, int k, int m) { 
    return Doc.data[m - 1].data[k - 1];
}

struct paragraph kth_paragraph(struct document Doc, int k) {
    return Doc.data[k - 1];
}

