class Solution {
public:
    string lastNonEmptyString(string s) {

        // why unordered_map ?
        // maine bola freq ke liye..
        // lekin freq kyu nikalu ? mai..
        // good question...🤷‍♂️

        // dekho question me mention hai ki 
        // ham sabki occurence ki pehli occurence remove krenge 
        // thik n..

        // ab n ek baat socho 
        // copy pe 5 gole bnanao
        // do ko A, do ko B aur ek ko c
        // rakho, ab jaise jaise tum har step me
        // first occur ko remove krte jaoge
        // socho ki last tak vhi elements bachenge jiski, freq
        // sabse jayda hogi..
        unordered_map<char,int> ump; 
        int maxi=0; 
        for(auto it:s){
            ump[it]++;
            // sabse maximum freq nikalne ke liye
            maxi=max(ump[it],maxi);
        }
        
        string ans="";

        // pichche se kyu traverse ?
        // dekho simple hai...hme hamesha se 
        // aage se hi remove kr rhe hai
        // to last me jo elmenent 
        // maximum time aaya hai    
        // uski last wali occur sabse last me htegi

        // nhi smjhe..koi na
        // aaaaaa
        // aage se ek ek krke , a ko remove kro, to sabse last me kaun
        // sa a hatega, jo sabse last me hai, vhi n
        // esiliye....last se traverse kiya ?
        // abhi bhi doubt hai....comment kro, smjha dunga..
        // aur exp ke sath...
        for(int i=s.size()-1;i>=0;i--){
            if(ump[s[i]]==maxi){
                // jo bhi element mila jiski  freq maximum hia
                // vo mere answer ka part hai
                // kyuki vo last tak bachega
                ans.push_back(s[i]);
                // minus esiliye kiya, taki ki
                // jab uska agla occur, aaye to,
                // uski freq ,maxi ke brabar na ho, kyuki ek hi occur
                // lenge n...
                // if doubt..pareshan nhi hona...
                // your friend abhirai1 is here..
                // feel free to ask (😊😊😊)
                ump[s[i]]--;
            }
        }

        // pichche se traverse kar rhe hai n
        // to answer ulta store ho gya hau
        // esiliye
        reverse(ans.begin(),ans.end());

        // happy coding 👍👍👍👍😊
        return ans;
    }
};
