class Solution:
    def numPrimeArrangements(self, n: int) -> int:
        MOD = 10 ** 9 + 7
        primes = 0
        for num in range(2, n + 1):
            is_prime = True
            divisor = 2
            while divisor * divisor <= num:
                if num % divisor == 0:
                    is_prime = False
                    break
                divisor += 1
            if is_prime:
                primes += 1
        result = 1
        for k in range(2, primes + 1):
            result = result * k % MOD
        for k in range(2, n - primes + 1):
            result = result * k % MOD
        return result

