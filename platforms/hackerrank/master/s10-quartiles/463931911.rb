#!/bin/ruby

def median(arr)
    n = arr.length
    if n % 2 == 1
        return arr[n / 2]
    else
        return (arr[n / 2 - 1] + arr[n / 2]) / 2
    end
end

n = gets.to_i
arr = gets.strip.split.map(&:to_i)

arr.sort!

q2 = median(arr)

if n % 2 == 0
    lower = arr[0...n/2]
    upper = arr[n/2...n]
else
    lower = arr[0...n/2]
    upper = arr[n/2+1...n]
end

q1 = median(lower)
q3 = median(upper)

puts q1
puts q2
puts q3
