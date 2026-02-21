combination = -> (n) do
    -> (r) do
        # Calculate nCr = n! / (r! * (n-r)!)
        # (1..x).inject(1, :*) is a quick way to calculate the factorial of x in Ruby
        n_factorial = (1..n).inject(1, :*)
        r_factorial = (1..r).inject(1, :*)
        n_minus_r_factorial = (1..(n - r)).inject(1, :*)
        
        n_factorial / (r_factorial * n_minus_r_factorial)
    end
end

n = gets.to_i
r = gets.to_i
nCr = combination.(n)
puts nCr.(r)
