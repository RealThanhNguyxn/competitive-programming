import re
from fractions import Fraction


class Solution:
    def fractionAddition(self, expression: str) -> str:
        total = Fraction(0)
        for term in re.finditer(r'[+-]?\d+/\d+', expression):
            total += Fraction(term.group())
        return f"{total.numerator}/{total.denominator}"
