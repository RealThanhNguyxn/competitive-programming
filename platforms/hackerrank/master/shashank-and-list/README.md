# Shashank and List

[Original problem](https://www.hackerrank.com/challenges/shashank-and-list)

- **Difficulty:** Medium

Shashank is a newbie to mathematics, and he is very excited after knowing that a given l of cardinality *N* has (*2<sup>N</sup> - 1*) non-empty sublist. He writes down all the non-empty sublists for a given set *A*. For each sublist, he calculates sublist\_sum, which is the sum of elements and denotes them by S<sub>1</sub>, S<sub>2</sub>, S<sub>3</sub>, ... , S<sub>(2<sup>N</sup>-1)</sub>.

He then defines a special\_sum, *P*.

P = 2<sup>S<sub>1</sub></sup>  + 2<sup>S<sub>2</sub></sup>  + 2<sup>S<sub>3</sub></sup>  .... + 2<sup>S<sub>(2<sup>N</sup>-1)</sub></sup> and reports P % (10<sup>9</sup> + 7).

**Input Format**   
The first line contains an integer *N*, i.e., the size of list *A*.   
The next line will contain *N* integers, each representing an element of list *A*.

**Output Format**   
Print special\_sum, P *modulo (10<sup>9</sup> + 7)*.

**Constraints**   
1 ≤ *N* ≤ 10<sup>5</sup>   
0 ≤ *a<sub>i</sub>* ≤ 10<sup>10</sup> , where *i ∈ [1 .. N]*

**Sample Input**

```
3
1 1 2
```

**Sample Output**

```
44
```

**Explanation**

For given list, sublist and calculations are given below   
1. {1} and 2<sup>1</sup> = 2   
2. {1} and 2<sup>1</sup> = 2   
3. {2} and 2<sup>2</sup> = 4   
4. {1,1} and 2<sup>2</sup> = 4   
5. {1,2} and 2<sup>3</sup> = 8   
6. {1,2} and 2<sup>3</sup> = 8   
7. {1,1,2} and 2<sup>4</sup> = 16   
So total sum will be 44.
