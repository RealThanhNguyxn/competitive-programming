class Solution(object):
    def strongPasswordCheckerII(self, password):
        if len(password) < 8:
            return False
        upp = []
        lower = []
        spec = []
        digi = []
        for enm,i in enumerate(password):
            if enm > 0 and password[enm-1] == password[enm]:
                return False
            if i.isupper() :
                upp.append(i)
            elif i.isdigit():
                digi.append(i)
            elif i in "!@#$%^&*()-+":
                spec.append(i)
            elif i.lower():
                lower.append(i)
        if not len(upp) or not len(lower) or not len(spec) or not len(digi):
            return False
        return True
        
