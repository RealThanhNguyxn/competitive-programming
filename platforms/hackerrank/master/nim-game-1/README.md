# Introduction to Nim Game

[Original problem](https://www.hackerrank.com/challenges/nim-game-1)

- **Difficulty:** Easy

[Nim](https://en.wikipedia.org/wiki/Nim) is the most famous two-player algorithm game. The basic rules for this game are as follows:

* The game starts with a number of piles of stones. The number of stones in each pile may not be equal.
* The players alternately pick up $1$ or more stones from $1$ pile
* The player to remove the last stone wins.

For example, there are $n=3$ piles of stones having $pile = [3, 2, 4]$ stones in them. Play may proceed as follows:

```
Player  Takes           Leaving
                        pile=[3,2,4]
1       2 from pile[1]  pile=[3,4]
2       2 from pile[1]  pile=[3,2]
1       1 from pile[0]  pile=[2,2]
2       1 from pile[0]  pile=[1,2]
1       1 from pile[1]  pile=[1,1]
2       1 from pile[0]  pile=[0,1]
1       1 from pile[1]  WIN
```

Given the value of $n$ and the number of stones in each pile, determine the game's winner if both players play optimally.

**Function Desctription**

Complete the *nimGame* function in the editor below. It should return a string, either `First` or `Second`.

nimGame has the following parameter(s):

* *pile*: an integer array that represents the number of stones in each pile

## Input Format

The first line contains an integer, $g$, denoting the number of games they play.

Each of the next $g$ pairs of lines is as follows:

1. The first line contains an integer $n$, the number of piles.
2. The next line contains $n$ space-separated integers $pile[i]$, the number of stones in each pile.

## Constraints

* $1 \le g \le 100$
* $1 \le n \le 100$
* $0 \le s_i \le 100$
* Player 1 always goes first.

## Output Format

For each game, print the name of the winner on a new line (i.e., either `First` or `Second`).

## Sample Input

```
2
2
1 1
3
2 1 4
```

## Sample Output

```
Second
First
```

## Explanation

In the first case, there are [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) piles of [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) stones. Player [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) has to remove one pile on the first move. Player [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) removes the second for a win.

In the second case, there are [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) piles of [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) stones. If player [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) removes any one pile, player [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) can remove all but one of another pile and force a win. If player [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) removes less than a pile, in any case, player [formula on the original problem](https://www.hackerrank.com/challenges/nim-game-1/problem) can force a win as well, given optimal play.
