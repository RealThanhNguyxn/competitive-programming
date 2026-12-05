# Weather Observation Station 5

[Original problem](https://www.hackerrank.com/challenges/weather-observation-station-5)

- **Difficulty:** Easy

Query the two cities in **STATION** with the shortest and longest *CITY* names, as well as their respective lengths (i.e.: number of characters in the name). If there is more than one smallest or largest city, choose the one that comes first when ordered alphabetically.   
The **STATION** table is described as follows:

![](images/81fdcf87607d6f297f9dc684dbdea3dd524d3d7d26a71a27493a99b82604d308.jpg "Station.jpg")

where **LAT\_N** is the northern latitude and **LONG\_W** is the western longitude.

## Sample Input

For example, **CITY** has four entries: **DEF, ABC, PQRS** and **WXY**.

## Sample Output

```
ABC 3
PQRS 4
```

## Explanation

When ordered alphabetically, the **CITY** names are listed as **ABC, DEF, PQRS,** and **WXY**, with lengths [formula on the original problem](https://www.hackerrank.com/challenges/weather-observation-station-5/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/weather-observation-station-5/problem). The longest name is **PQRS**, but there are [formula on the original problem](https://www.hackerrank.com/challenges/weather-observation-station-5/problem) options for shortest named city. Choose **ABC**, because it comes first alphabetically.

**Note**   
You can write two separate queries to get the desired output. It need not be a single query.
