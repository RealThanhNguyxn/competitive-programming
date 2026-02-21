SELECT
    d.submission_date,
    vc.unique_hacker_count,
    tp.hacker_id,
    h.name
FROM
    (SELECT DISTINCT submission_date FROM Submissions) d
JOIN
    (
        SELECT
            q.submission_date,
            COUNT(*) AS unique_hacker_count
        FROM
            (
                SELECT DISTINCT
                    s1.submission_date,
                    s1.hacker_id
                FROM Submissions s1
                WHERE (
                    SELECT COUNT(DISTINCT s2.submission_date)
                    FROM Submissions s2
                    WHERE s2.hacker_id = s1.hacker_id
                      AND s2.submission_date <= s1.submission_date
                ) = DATEDIFF(s1.submission_date, '2016-03-01') + 1
            ) q
        GROUP BY q.submission_date
    ) vc
    ON d.submission_date = vc.submission_date
JOIN
    (
        SELECT
            c.submission_date,
            MIN(c.hacker_id) AS hacker_id
        FROM
            (
                SELECT
                    submission_date,
                    hacker_id,
                    COUNT(*) AS cnt
                FROM Submissions
                GROUP BY submission_date, hacker_id
            ) c
        JOIN
            (
                SELECT
                    submission_date,
                    MAX(cnt) AS max_cnt
                FROM
                    (
                        SELECT
                            submission_date,
                            hacker_id,
                            COUNT(*) AS cnt
                        FROM Submissions
                        GROUP BY submission_date, hacker_id
                    ) z
                GROUP BY submission_date
            ) m
            ON c.submission_date = m.submission_date
           AND c.cnt = m.max_cnt
        GROUP BY c.submission_date
    ) tp
    ON d.submission_date = tp.submission_date
JOIN Hackers h
    ON tp.hacker_id = h.hacker_id
ORDER BY d.submission_date;
