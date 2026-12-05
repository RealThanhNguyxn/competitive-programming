# Re.findall() & Re.finditer()

[Original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer)

- **Difficulty:** Easy

### <sub>[re.findall()](https://docs.python.org/2/library/re.html#re.findall)</sub>

The expression *re.findall()* returns all the non-overlapping matches of patterns in a string as a list of strings.   
<sub>**Code**</sub>

```
>>> import re
>>> re.findall(r'\w','http://www.hackerrank.com/')
['h', 't', 't', 'p', 'w', 'w', 'w', 'h', 'a', 'c', 'k', 'e', 'r', 'r', 'a', 'n', 'k', 'c', 'o', 'm']
```

### <sub>[re.finditer()](https://docs.python.org/2/library/re.html#re.finditer)</sub>

The expression *re.finditer()* returns an iterator yielding `MatchObject` instances over all non-overlapping matches for the *re* pattern in the string.   
<sub>**Code**</sub>

```
>>> import re
>>> re.finditer(r'\w','http://www.hackerrank.com/')
<callable-iterator object at 0x0266C790>
>>> map(lambda x: x.group(),re.finditer(r'\w','http://www.hackerrank.com/'))
['h', 't', 't', 'p', 'w', 'w', 'w', 'h', 'a', 'c', 'k', 'e', 'r', 'r', 'a', 'n', 'k', 'c', 'o', 'm']
```

---

**Task**   
You are given a string $S$. It consists of alphanumeric characters, spaces and symbols(`+`,`-`).   
Your task is to find all the substrings of $S$ that contains $2$ or more vowels.   
Also, these substrings must lie in between $2$ consonants and should contain vowels only.

<sub>**Note :   
Vowels are defined as: `AEIOU` and `aeiou`.   
Consonants are defined as: `QWRTYPSDFGHJKLZXCVBNM` and `qwrtypsdfghjklzxcvbnm`**.</sub>

## Input Format

A single line of input containing string $S$.

**Constraints**

$0 < len(S) < 100$

## Output Format

Print the matched substrings in their order of occurrence on separate lines.   
If no match is found, print `-1`.

## Sample Input

```
rabcdeefgyYhFjkIoomnpOeorteeeeet
```

## Sample Output

```
ee
Ioo
Oeo
eeeee
```

## Explanation

**ee** is located between consonant [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem).   
**Ioo** is located between consonant [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem).   
**Oeo** is located between consonant [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem).   
**eeeee** is located between consonant [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/re-findall-re-finditer/problem).
