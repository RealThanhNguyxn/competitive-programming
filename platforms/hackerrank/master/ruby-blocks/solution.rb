def factorial
  yield
end

n = gets.to_i

factorial do
  i = n - 1
  result = n
  while i > 0
    result *= i
    i -= 1
  end
  puts result
end
