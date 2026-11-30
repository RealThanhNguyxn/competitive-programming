import re


class Solution:
    def solveEquation(self, equation: str) -> str:
        def parse(side):
            coeff = 0
            const = 0
            for match in re.finditer(r'[+-]?[^+-]+', side):
                term = match.group()
                if term.endswith('x'):
                    num = term[:-1]
                    if num in ('', '+'):
                        coeff += 1
                    elif num == '-':
                        coeff -= 1
                    else:
                        coeff += int(num)
                else:
                    const += int(term)
            return coeff, const

        left, right = equation.split('=')
        left_coeff, left_const = parse(left)
        right_coeff, right_const = parse(right)
        a = left_coeff - right_coeff
        b = right_const - left_const
        if a == 0:
            return "Infinite solutions" if b == 0 else "No solution"
        return f"x={b // a}"
