WITH counts AS (
    SELECT 
        h.hacker_id,
        h.name,
        COUNT(c.challenge_id) AS cnt
    FROM Hackers h
    JOIN Challenges c
      ON h.hacker_id = c.hacker_id
    GROUP BY h.hacker_id, h.name
),
distinct_counts AS (
    SELECT
        cnt,
        COUNT(*) AS freq
    FROM counts
    GROUP BY cnt
)
SELECT
    c.hacker_id,
    c.name,
    c.cnt
FROM counts c
JOIN distinct_counts dc
  ON c.cnt = dc.cnt
WHERE dc.freq = 1
   OR c.cnt = (SELECT MAX(cnt) FROM counts)
ORDER BY c.cnt DESC, c.hacker_id;
