SELECT
    t.hacker_id,
    h.name,
    SUM(t.best_score) AS total_score
FROM (
    SELECT
        hacker_id,
        challenge_id,
        MAX(score) AS best_score
    FROM Submissions
    GROUP BY
        hacker_id, challenge_id
) AS t
JOIN Hackers AS h 
    ON t.hacker_id = h.hacker_id
GROUP BY
    t.hacker_id, h.name
HAVING
    SUM(t.best_score) > 0
ORDER BY
    total_score DESC,
    t.hacker_id ASC;
