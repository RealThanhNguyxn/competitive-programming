SELECT
    b.N,
    CASE
        WHEN b.P IS NULL THEN 'Root'
        WHEN EXISTS (SELECT 1 FROM BST AS c WHERE c.P = b.N) THEN 'Inner'
        ELSE 'Leaf'
    END AS node_type
FROM BST AS b
ORDER BY b.N;
