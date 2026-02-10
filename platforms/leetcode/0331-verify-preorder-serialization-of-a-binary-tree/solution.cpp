class Solution {
public:
    bool isValidSerialization(string preorder) {
        if(preorder.empty())
            return false;
        // initally we have one empty i.e for root node so capacity = 1
        int capacity = 1;
        for(int i=0;i<preorder.size();i++){
            // ',' skip
            if(preorder[i]==',')
                continue;
            // if we aren't skiping it means we have either non-null / null node
            // so it take one place to put them in tree
            capacity--;
            if(capacity<0)
                return false;
            // it means we have non null node other then root node it increase 2 places i.e left
            // and right so capicity going to increase by one

            if(preorder[i]!='#'){
                // take multidigit number as one character not diffrent character otherwise
                // each character take capacity
                while(i<preorder.size() && preorder[i]!=','){
                    i++;
                }
                capacity +=2;
            }
                
            
        }
        if(capacity==0)
            return true;
        return false;
    }
};
