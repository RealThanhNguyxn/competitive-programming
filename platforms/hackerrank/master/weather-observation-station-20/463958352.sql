WITH ordered AS (
    SELECT 
        LAT_N,
        ROW_NUMBER() OVER (ORDER BY LAT_N) AS rn,
        COUNT(*) OVER () AS total
    FROM STATION
)

SELECT
    ROUND(
        AVG(LAT_N),
        4
    ) AS median
FROM ordered
WHERE 
    rn = CEIL(total / 2.0)
    OR rn = FLOOR((total + 1) / 2.0);
