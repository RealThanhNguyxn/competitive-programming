class Solution:
    def basicCalculatorIV(self, expression: str, evalvars: list[str], evalints: list[int]) -> list[str]:
        values = dict(zip(evalvars, evalints))
        tokens = []
        index = 0
        while index < len(expression):
            char = expression[index]
            if char == " ":
                index += 1
            elif char.isdigit() or char.isalpha():
                end = index
                while end < len(expression) and (expression[end].isdigit() or expression[end].isalpha()):
                    end += 1
                tokens.append(expression[index:end])
                index = end
            else:
                tokens.append(char)
                index += 1
        position = 0

        def add(first, second, sign=1):
            result = dict(first)
            for monomial, coeff in second.items():
                result[monomial] = result.get(monomial, 0) + sign * coeff
                if result[monomial] == 0:
                    del result[monomial]
            return result

        def multiply(first, second):
            result = {}
            for mono1, coeff1 in first.items():
                for mono2, coeff2 in second.items():
                    monomial = tuple(sorted(mono1 + mono2))
                    result[monomial] = result.get(monomial, 0) + coeff1 * coeff2
                    if result[monomial] == 0:
                        del result[monomial]
            return result

        def parse_expression():
            nonlocal position
            result = parse_term()
            while position < len(tokens) and tokens[position] in ("+", "-"):
                operator = tokens[position]
                position += 1
                term = parse_term()
                result = add(result, term, 1 if operator == "+" else -1)
            return result

        def parse_term():
            nonlocal position
            result = parse_factor()
            while position < len(tokens) and tokens[position] == "*":
                position += 1
                result = multiply(result, parse_factor())
            return result

        def parse_factor():
            nonlocal position
            token = tokens[position]
            position += 1
            if token == "(":
                result = parse_expression()
                position += 1
                return result
            if token == "-":
                return {mono: -coeff for mono, coeff in parse_factor().items()}
            if token.isdigit():
                return {(): int(token)}
            if token in values:
                return {(): values[token]}
            return {(token,): 1}

        result = parse_expression()
        terms = [(mono, coeff) for mono, coeff in result.items() if coeff != 0]
        terms.sort(key=lambda item: (-len(item[0]), item[0]))
        output = []
        for monomial, coeff in terms:
            if monomial:
                output.append(str(coeff) + "*" + "*".join(monomial))
            else:
                output.append(str(coeff))
        return output

