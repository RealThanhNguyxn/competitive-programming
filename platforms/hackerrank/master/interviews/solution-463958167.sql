SELECT 
    c.contest_id,
    c.hacker_id,
    c.name,
    SUM(ss.total_submissions) AS total_submissions,
    SUM(ss.total_accepted_submissions) AS total_accepted_submissions,
    SUM(vs.total_views) AS total_views,
    SUM(vs.total_unique_views) AS total_unique_views
FROM Contests c
JOIN Colleges col 
    ON c.contest_id = col.contest_id
JOIN Challenges ch 
    ON col.college_id = ch.college_id
/* 1. Aggregate Submissions beforehand to avoid duplicates */
LEFT JOIN (
    SELECT 
        challenge_id,
        SUM(total_submissions) AS total_submissions,
        SUM(total_accepted_submissions) AS total_accepted_submissions
    FROM Submission_Stats
    GROUP BY challenge_id
) ss ON ch.challenge_id = ss.challenge_id
/* 2. Aggregate Views beforehand to avoid duplicates */
LEFT JOIN (
    SELECT 
        challenge_id,
        SUM(total_views) AS total_views,
        SUM(total_unique_views) AS total_unique_views
    FROM View_Stats
    GROUP BY challenge_id
) vs ON ch.challenge_id = vs.challenge_id
/* Group by the contest identifiers */
GROUP BY 
    c.contest_id, 
    c.hacker_id, 
    c.name
/* Exclude contests where all 4 sums are 0 or NULL */
HAVING SUM(ss.total_submissions) > 0 
    OR SUM(ss.total_accepted_submissions) > 0 
    OR SUM(vs.total_views) > 0 
    OR SUM(vs.total_unique_views) > 0
/* Sort output by contest_id ascending */
ORDER BY 
    c.contest_id;
