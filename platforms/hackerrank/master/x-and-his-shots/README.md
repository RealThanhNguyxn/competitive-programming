# Mr. X and His Shots

[Original problem](https://www.hackerrank.com/challenges/x-and-his-shots)

- **Difficulty:** Medium

A cricket match is going to be held. The field is represented by a 1D plane. A cricketer, Mr. X has $N$ favorite shots. Each shot has a particular range.
The range of the $i^{th}$ shot is from $A$<sub>i</sub> to $B$<sub>i</sub>. That means his favorite shot can be anywhere in this range. Each player on the opposite team
can field only in a particular range. Player $i$ can field from $C$<sub>i</sub> to $D$<sub>i</sub>. You are given the $N$ favorite shots of Mr. X and the range of $M$ players.  
  
$\ Si \$ represents the strength of each player i.e. the number of shots player $i$ can stop.   
Your task is to find:

$\left(\sum_{i=1}^m Si \right )$.

**Game Rules**: A player can stop the $i^{th}$ shot if the range overlaps with the player's fielding range.  
  
For more clarity about overlapping, study the following figure:

![](images/e3ddbadf626e96c94efaccd528a5ac6e496b6a84001cc82df6d68ede6905279d.png "L.png")

## Input Format

The first line consists of two space separated integers, $N$ and $M$.  
Each of the next $N$ lines contains two space separated integers. The $i^{th}$ line contains $A_i$ and $B_i$.  
Each of the next $M$ lines contains two integers. The $i^{th}$ line contains integers $C_i$ and $D_i$.

## Output Format

You need to print the sum of the strengths of all the players: $\left(\sum_{i=1}^m Si \right )$.

**Constraints**:

$1 ≤ N, M ≤ 10^5$   
$1 \le  A_i , B_i , C_i, D_i \le 10^8$

## Sample Input

```
4 4                
1 2 
2 3
4 5
6 7
1 5
2 3
4 7
5 7
```

## Sample Output

```
9
```

## Explanation

*Player 1* can stop the 1st, 2nd and 3rd shot so the strength is [formula on the original problem](https://www.hackerrank.com/challenges/x-and-his-shots/problem).  
*Player 2* can stop the 1st and 2nd shot so the strength is [formula on the original problem](https://www.hackerrank.com/challenges/x-and-his-shots/problem).  
*Player 3* can stop the 3rd and 4th shot so the strength is [formula on the original problem](https://www.hackerrank.com/challenges/x-and-his-shots/problem).  
*Player 4* can stop the 3rd and 4th shot so the strength is [formula on the original problem](https://www.hackerrank.com/challenges/x-and-his-shots/problem).

The sum of the strengths of all the players is [formula on the original problem](https://www.hackerrank.com/challenges/x-and-his-shots/problem).
