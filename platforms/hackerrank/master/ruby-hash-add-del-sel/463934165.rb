

# 1. Add a key-value pair [543121, 100] using store
hackerrank.store(543121, 100)

# 2. Retain all key-value pairs where keys are Integers
hackerrank.keep_if { |key, value| key.is_a? Integer }

# 3. Delete all key-value pairs where keys are even-valued
hackerrank.delete_if { |key, value| key.even? }
