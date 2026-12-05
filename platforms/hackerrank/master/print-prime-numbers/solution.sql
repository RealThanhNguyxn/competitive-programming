WITH RECURSIVE numbers AS (
    SELECT 2 AS num
    UNION ALL
    SELECT num + 1
    FROM numbers
    WHERE num < 1000
),
primes AS (
    SELECT n.num
    FROM numbers n
    WHERE NOT EXISTS (
        SELECT 1
        FROM numbers m
        WHERE m.num < n.num
          AND m.num > 1
          AND n.num % m.num = 0
    )
)
SELECT GROUP_CONCAT(num SEPARATOR '&') AS prime_numbers
FROM primes;
