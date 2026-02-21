#!/bin/ruby

def median(arr)
  n = arr.length
  if n % 2 == 1
    return arr[n/2].to_f
  else
    return (arr[n/2 - 1] + arr[n/2]) / 2.0
  end
end

n = gets.to_i
values = gets.strip.split.map(&:to_i)
freqs = gets.strip.split.map(&:to_i)

expanded = []
values.each_with_index do |v, i|
  freqs[i].times do
    expanded << v
  end
end

expanded.sort!

total = expanded.length

# lower and upper halves
if total % 2 == 0
  lower = expanded[0...total/2]
  upper = expanded[total/2...total]
else
  lower = expanded[0...total/2]
  upper = expanded[(total/2 + 1)...total]
end

q1 = median(lower)
q3 = median(upper)

iqr = q3 - q1
puts sprintf('%.1f', iqr)
