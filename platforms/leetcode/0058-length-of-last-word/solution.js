/**
 * @param {string} s
 * @return {number}
 */
var lengthOfLastWord = function(s) {
  let length=s.length-1;
  let count=0;

  while(length>=0){
    if(s[length]!==' '){
        count++;
    }
    else if(count > 0){
        return count;
    }
    length--;
  }
    return count;
};
