class Solution:
    def canConvertString(self, s: str, t: str, k: int) -> bool:

        if len(s) != len(t): return False               # Example: s = "aacdd" , t = "bbcdf" , k = 30

        c = Counter([(ord(t[i]) - ord(s[i])) % 26       # Counter([1,  1,  0,  0,  2]) = {1: 2, 0: 2, 2: 1} 
                            for i in range(len(s))])    #          |   |   |   |   |
                                                        #         a:b a:b c:c d:d d:f 

        return all((c[i]-1)*26 + i <= k                 #  all( (1-1)*26 + 1 <= 30, (1-1)*26 + 1 <= 30, (2-1)*26 + 1 <= 30)
                            for i in c if i)            #  all(True,True,True)
                                                        #  return True 
