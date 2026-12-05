# Mars Exploration

[Original problem](https://www.hackerrank.com/challenges/mars-exploration)

- **Difficulty:** Easy

A space explorer's ship crashed on Mars! They send a series of `SOS` messages to Earth for help.

![](images/e1021b1e8e71af6b21c768eb7d02625fda7cf8bdeed23241afa15604cdc3014a.jpg "NASA_Mars_Rover.jpg")

Letters in some of the `SOS` messages are altered by cosmic radiation during transmission. Given the signal received by Earth as a string, $s$, determine how many letters of the `SOS` message have been changed by radiation.

**Example**

$s = \text{'SOSTOT'}$

The original message was `SOSSOS`. Two of the message's characters were changed in transit.

**Function Description**

Complete the *marsExploration* function in the editor below.

marsExploration has the following parameter(s):

* *string s:* the string as received on Earth

**Returns**

* *int:* the number of letters changed during transmission

## Input Format

There is one line of input: a single string, $s$.

## Constraints

* $1 \le \text{ length of }s \le 99$
* $\text{ length of }s \text{ modulo } \ 3=0$
* $s$ will contain only uppercase English letters, ascii[A-Z].

## Sample Input 0

```
SOSSPSSQSSOR
```

## Sample Output 0

```
3
```

## Explanation 0

[formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem) = **SOSSPSSQSSOR**, and signal length [formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem). They sent [formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem) `SOS` messages (i.e.: [formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem)).

```
Expected signal: SOSSOSSOSSOS
Recieved signal: SOSSPSSQSSOR
Difference:          X  X   X
```

## Sample Input 1

```
SOSSOT
```

## Sample Output 1

```
1
```

## Explanation 1

[formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem) = **SOSSOT**, and signal length [formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem). They sent [formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem) `SOS` messages (i.e.: [formula on the original problem](https://www.hackerrank.com/challenges/mars-exploration/problem)).

```
Expected Signal: SOSSOS     
Received Signal: SOSSOT
Difference:           X
```

## Sample Input 2

```
SOSSOSSOS
```

## Sample Output 2

```
0
```

## Explanation 2

Since no character is altered, return 0.
