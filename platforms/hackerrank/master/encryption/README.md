# Encryption

[Original problem](https://www.hackerrank.com/challenges/encryption)

- **Difficulty:** Medium

An English text needs to be encrypted using the following encryption scheme.   
First, the spaces are removed from the text. Let $L$ be the length of this text.   
Then, characters are written into a grid, whose rows and columns have the following constraints:

$$
\lfloor\sqrt{L}\rfloor \le row \le column \le \lceil\sqrt{L}\rceil\text{, where }\lfloor x \rfloor \text{ is floor function and }\lceil x \rceil\text{ is ceil function}
$$

**Example**

$s = \texttt{if man was meant to stay on the ground god would have given us roots}$

After removing spaces, the string is $54$ characters long. $\sqrt{54}$ is between $7$ and $8$, so it is written in the form of a grid with 7 rows and 8 columns.

```
ifmanwas  
meanttos          
tayonthe  
groundgo  
dwouldha  
vegivenu  
sroots
```

* Ensure that $rows \times columns \ge L$
* If multiple grids satisfy the above conditions, choose the one with the minimum area, i.e. $rows \times columns$.

The encoded message is obtained by displaying the characters of each column, with a space between column texts. The encoded message for the grid above is:

`imtgdvs fearwer mayoogo anouuio ntnnlvt wttddes aohghn sseoau`

Create a function to encode a message.

**Function Description**

Complete the *encryption* function in the editor below.

encryption has the following parameter(s):

* *string s:* a string to encrypt

**Returns**

* *string:* the encrypted string

## Input Format

One line of text, the string $s$

## Constraints

$1 \le \text{ length of }s \le 81$   
$s$ contains characters in the range ascii[a-z] and space, ascii(32).

## Sample Input

```
haveaniceday
```

**Sample Output 0**

```
hae and via ecy
```

**Explanation 0**

[formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem), [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) is between [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem).   
Rewritten with [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) rows and [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) columns:

```
have
anic
eday
```

**Sample Input 1**

```
feedthedog    
```

**Sample Output 1**

```
fto ehg ee dd
```

**Explanation 1**

[formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem), [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) is between [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem).   
Rewritten with [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) rows and [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) columns:

```
feed
thed
og
```

**Sample Input 2**

```
chillout
```

**Sample Output 2**

```
clu hlt io
```

**Explanation 2**

[formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem), [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) is between [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem).   
Rewritten with [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) columns and [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) rows ([formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem) so we have to use [formula on the original problem](https://www.hackerrank.com/challenges/encryption/problem).)

```
chi
llo
ut
```
