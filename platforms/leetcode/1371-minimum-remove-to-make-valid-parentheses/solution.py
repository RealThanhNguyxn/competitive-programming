class Solution:
    def minRemoveToMakeValid(self, s: str) -> str:
        s_list = list(s)
        stack = []
        
        for i, char in enumerate(s_list):
            if char == '(':
                stack.append(i)
            elif char == ')':
                if stack:
                    # Found a matching pair, remove the index of the '(' from the stack
                    stack.pop()
                else:
                    # Unmatched ')', mark for removal
                    s_list[i] = ""
                    
        # Any remaining indices in the stack are unmatched '('
        for i in stack:
            s_list[i] = ""
            
        # Join the list back into a string
        return "".join(s_list)
