class Solution:
    def parseBoolExpr(self, expression: str) -> bool:
        stack = []
        for char in expression:
            if char == ",":
                continue
            if char == ")":
                values = []
                while stack[-1] != "(":
                    values.append(stack.pop())
                stack.pop()
                operator = stack.pop()
                if operator == "!":
                    stack.append(not values[0])
                elif operator == "&":
                    stack.append(all(values))
                else:
                    stack.append(any(values))
            elif char == "t":
                stack.append(True)
            elif char == "f":
                stack.append(False)
            else:
                stack.append(char)
        return stack[0]

