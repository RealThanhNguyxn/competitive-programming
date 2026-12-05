# Vertical Rooks

[Original problem](https://www.hackerrank.com/challenges/vertical-rooks)

- **Difficulty:** Medium

HackerChess is a variant of chess played at HackerRank. It is a game played between two players who make moves in turns until one of them cannot make any move. The player who cannot make a move loses the game and the other player is declared the winner. The game is played on a board with $n$ rows and $n$ columns. The only pieces used in the game are rooks. A rook in HackerChess moves only vertically, which means that in never leaves a column to which it belongs. Moreover, in a single move, a rook moves through any number of unoccupied cells. Notice that there are no captures in HackerChess, two rooks cannot occupy the same cell, and a rook cannot jump over another rook. Each player has exactly one rook in each of the $n$ columns of the board.

Given the initial position of the rooks and knowing that the second player makes the first move, decide who will win the game if both players play optimally.

## Input Format

In the first line, there is a single integer $t$ denoting the number of games to be played. After that, descriptions of $t$ games follow:

In the first line, there is a single integer $n$ denoting the size of the board. Next, $n$ lines follow. In the $i$-th of them there is a single integer $r_{1,i}$ denoting the row of the rook belonging to the first player placed in the $i$-th column. After that, another $n$ lines follow. In the $i$-th of them there is a single integer $r_{2,i}$ denoting the row of the rook belonging to the second player placed in the $i$-th column.

## Constraints

* $1 \leq t \leq 10$
* $2 \leq n \leq 2000$
* $1 \leq r_{1,i}, r_{2,i} \leq n$
* $r_{1,i} \neq r_{2,i}$

## Output Format

Print exactly $t$ lines. In the $i$-th of them, print `player-1` if the first player will win the $i$-th game. Otherwise, print `player-2` in this line.

## Sample Input 0

```
1
3
1
2
2
3
1
1
```

## Sample Output 0

```
player-2
```

## Explanation 0

There is only one game player in the sample input. The game is played on the board with [formula on the original problem](https://www.hackerrank.com/challenges/vertical-rooks/problem) rows and [formula on the original problem](https://www.hackerrank.com/challenges/vertical-rooks/problem) columns. Let's denote the first player's rooks as red rooks and the second player's rooks as green ones. Then the initial position of the game looks like this:

![image](images/2f1d046ed9f00ff3ca6ed2894ccec4f97db44066c6ec56eafbaf5e2829d9d687.jpg)

The second player moves first and he can move his rook in the first column to the second row. After this move, the position looks as follows:

![image](images/64f3aed083da62ad3f9964f9c5265d68a8acd306d9246367fc47c6f71cfea457.jpg)

Next, it is the first player's turn. He cannot make any move with his rook in the first column, so he has to make a move in the second or the third column. Without the loss of generality, let's assume that he makes a move in the second column. He can only make one such move, i.e. move the rook from the second to the third row. This results in the following position:

![image](images/25398d496db5ddd43fa7e6aea6e8bbee1436f5385125fcf8fa2e19df29aff8c6.jpg)

After that, the best move for the second player is to move his rook in the second column from the first to the second row. After this move, the position looks like this:

![image](images/2057bf1c195c687176dfcbb911fd76d3110d2428941a4f89d0e8efa5674dc216.jpg)

Next, it is again the first player's move. The only move he can make is to move his rook in the third column from the second to the third row. It results in the following position:

![image](images/1ed988596f0869170a799236e108141e95df7550232b11ee419a96247564fdc0.jpg)

Then, the best move for the second player is to move his rook in the third column from the first to the second row. After that, the position looks as follows:

![image](images/a594c3e6032248a4c65dde896a88dcf5818e670bc2bad88f3d96d1cb612b1ab5.jpg)

Next, it is the first player's move, but since he is unable to make any valid move, he loses and the second player is declared a winner.

It shows that regardless of the first player's moves, the second player has a strategy leading to his victory.

## Sample Input 1

```
1
4
3
3
3
3
4
4
4
4
```

## Sample Output 1

```
player-1
```

## Explanation 1

Second player cannot make a move so [formula on the original problem](https://www.hackerrank.com/challenges/vertical-rooks/problem) is the winner.
