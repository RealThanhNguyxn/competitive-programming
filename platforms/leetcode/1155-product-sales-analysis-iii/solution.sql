SELECT
  s.product_id,
  f.min_year AS first_year,
  s.quantity,
  s.price
FROM Sales s
JOIN (
  SELECT product_id, MIN(year) AS min_year
  FROM Sales
  GROUP BY product_id
) f
  ON s.product_id = f.product_id
 AND s.year = f.min_year;
