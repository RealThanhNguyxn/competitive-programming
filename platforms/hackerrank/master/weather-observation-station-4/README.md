# Weather Observation Station 4

[Original problem](https://www.hackerrank.com/challenges/weather-observation-station-4)

- **Difficulty:** Easy

Find the difference between the total number of **CITY** entries in the table and the number of distinct **CITY** entries in the table.   
The **STATION** table is described as follows:

![](images/81fdcf87607d6f297f9dc684dbdea3dd524d3d7d26a71a27493a99b82604d308.jpg "Station.jpg")

where **LAT\_N** is the northern latitude and **LONG\_W** is the western longitude.

For example, if there are three records in the table with **CITY** values 'New York', 'New York', 'Bengalaru', there are 2 different city names: 'New York' and 'Bengalaru'. The query returns $1$, because $\text{total number of records} - \text{number of unique city names} = 3 - 2 = 1$.
