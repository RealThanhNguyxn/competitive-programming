# Two Strings Game

[Original problem](https://www.hackerrank.com/challenges/two-strings-game)

- **Difficulty:** Expert

Consider the following game for two players:

There are two strings A and B. Initially, some strings A' and B' are written on the sheet of paper. A' is always a substring of A and B' is always a substring of B. A move consists of appending a letter to **exactly one** of these strings: either to A' or to B'. After the move the constraint of A' being a substring of A and B' is a substring of B should still be satisfied. Players take their moves alternately. We call a pair (A', B') a position.

Two players are playing this game optimally. That means that if a player has a move that leads to his/her victory, he/she will definitely use this move. If a player is unable to make a move, he loses.

Alice and Bob are playing this game. Alice makes the first move. As always, she wants to win and this time she does a clever trick. She wants the starting position to be the *K<sup>th</sup>* lexicographically winning position for the first player (i.e. her). Consider two positions (A'<sub>1</sub>, B'<sub>1</sub>) and (A'<sub>2</sub>, B'<sub>2</sub>). We consider the first position lexicographically smaller than the second if A1 is lexicographically smaller than A2, or if A1 is equal to A2 and B1 is lexicographically smaller than B2.

Please help her to find such a position, knowing the strings A, B and the integer *K*.

**Note**: An empty string has higher precedence than character `"a"`

## Input Format

The first line of input consists of three integers, separated by a single space: N, M and K denoting the length of *A*, the length of *B* and K respectively.
The second line consists of N small latin letters, corresponding to the string A.
The third line consists of M small latin letters, corresponding to the string B.

## Constraints

1 <= N, M <= 3 \* 10<sup>5</sup>   
1 <= K <= 10<sup>18</sup>

## Output Format

Output A' on the first line of input and B' on the second line of input. Please, pay attention that some of these strings can be empty.
If there's no such pair, output "no solution" without quotes.

## Sample Input 0

```
2 1 3
ab
c
```

## Sample Output 0

```
a
c
```

## Explanation 0

The given strings are [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem). So there are [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) = [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ways to fill a starting position (each character has two options, either to be present or not present).

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["", ""] : If this is the start position, Alice will append [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem). So, the next two moves will consist of appending [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) respectively. So, Bob will suffer lack of moves and hence Alice wins.

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["", "c"] : If this is the start position, Alice will append [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem). Now, Bob will suffer lack of moves and hence Alice wins.

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["a", ""] : If Alice appends [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) then Bob will append [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) and if Alice appends [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) then Bob will append [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem). So Alices looses.

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["a", "c"] : If this is the start position, Alice will append [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem). Now, Bob will suffer lack of moves and hence Alice wins.

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["ab", ""] : If this is the start position, Alice will append [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem). Now, Bob will suffer lack of moves and hence Alice wins.

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["ab", "c"] : If this is the start position, Alice will suffer lack of moves and hence he looses.

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["b", ""] : If this is the start position, Alice will append [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) to [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem). Now, Bob will suffer lack of moves and hence Alice wins.

[formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) ["b", "c"] : If this is the start position, Alice will suffer lack of moves and hence he looses.

So, the list of start positions in lexicographical order where Alice wins are: ["", ""], ["", "c"], ["a", "c"], ["ab", ""], ["b", ""]. The [formula on the original problem](https://www.hackerrank.com/challenges/two-strings-game/problem) one in this list is ["a", "c"].
