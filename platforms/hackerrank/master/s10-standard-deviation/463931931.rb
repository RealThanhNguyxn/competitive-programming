#!/bin/ruby

n = gets.to_i
arr = gets.strip.split.map(&:to_f)

# tính trung bình
sum = arr.reduce(0.0) { |s, x| s + x }
mean = sum / n

# tính tổng bình phương sai lệch
sum_sq = arr.reduce(0.0) do |s, x|
  diff = x - mean
  s + diff * diff
end

variance = sum_sq / n
std = Math.sqrt(variance)

# in ra 1 chữ số thập phân
puts sprintf('%.1f', std)
