/**************************\U0001f60e**************************/
function largestMerge(word1, word2) {
    let result = "";
    while (word1.length && word2.length) {
        if (word1 > word2) {
            result += word1.substring(0, 1);
            word1 = word1.substring(1);
        }
        else {
            result += word2.substring(0, 1);
            word2 = word2.substring(1);
        }
    }
    if (word1.length) {
        result += word1;
    }
    if (word2.length) {
        result += word2;
    }
    return result;

};
