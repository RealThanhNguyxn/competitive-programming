class Solution {
    public int mostWordsFound(String[] sentences) {
    int b=sentences.length;
    int maxword=0;

    String [] c=new String[b];
    for(String a:sentences){
        c=a.split(" ");
        int currentword=c.length;
        if(currentword>maxword){
            maxword=currentword;
        }

    }
    return maxword;
    }
}
