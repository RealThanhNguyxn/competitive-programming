require 'prime'

# Read the integer N from standard input
n = gets.to_i

# Generate an array of the first N palindromic primes
palindromic_primes = 2.upto(Float::INFINITY).lazy.select do |x| 
  x.to_s == x.to_s.reverse && x.prime? 
end.first(n)

# Print the resulting array
p palindromic_primes
