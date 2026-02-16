class Solution:
    def maxValue(self, n: str, x: int) -> str:
                                                #  Example: n = "673", x =  6
        x = str(x)                              #           n = "73", x = "6"  
        
        if n[0].isdigit():                      #  ch
            for ch in n:                        #  –––
                if ch < x:                      #  "6"
                    n = n.replace(ch,x+ch, 1)   #  "7"
                    return n                    #  "3"  ––> n = n.replace("3","63", 1)
                                                #             = "6763"
            return  n+x
                                                #  Example: n = "-13", x =  "4"
        for ch in n[1:]:                       
            if ch > x:                          #  ch
                n = n.replace(ch,x+ch, 1)       #  –––
                return n                        #  "1"
                                                #  "3"

        return  n+x                             #   ––> n + x = "-134"
