# Ollivander's Inventory

[Original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands)

- **Difficulty:** Medium

Harry Potter and his friends are at Ollivander's with Ron, finally replacing Charlie's old broken wand.

Hermione decides the best way to choose is by determining the minimum number of gold galleons needed to buy each *non-evil* wand of high power and age. Write a query to print the *id*, *age*, *coins\_needed*, and *power* of the wands that Ron's interested in, sorted in order of descending *power*. If more than one wand has same power, sort the result in order of descending *age*.

## Input Format

The following tables contain data on the wands in Ollivander's inventory:

* *Wands:* The *id* is the id of the wand, *code* is the code of the wand, *coins\_needed* is the total number of gold galleons needed to buy the wand, and *power* denotes the quality of the wand (the higher the power, the better the wand is). ![](images/04eeb7570841f1f1334298a0950f534f80b6ac0ff75a93cb771094ba0a42bf92.png)
* *Wands\_Property:* The *code* is the code of the wand, *age* is the age of the wand, and *is\_evil* denotes whether the wand is good for the dark arts. If the value of *is\_evil* is *0*, it means that the wand is not evil. The mapping between *code* and *age* is one-one, meaning that if there are two pairs, $(code_1,\ age_1)$ and $(code_2,\ age_2)$, then $code_1 \neq code_2$ and $age_1 \neq age_2$.![](images/5e8b655cf63137e3afb5987b9b5c428e34fd76b55fdcb22126fcf0c755aadc04.png)

---

## Sample Input

*Wands* Table: ![](images/ad268e6c866380049b61e51e4b047359a70f4e341a9a9d7df7e794c126eab0b4.png)
*Wands\_Property* Table: ![](images/a626fd3e185cddb86d2ea99ff5c26ecc5eb37e9abcbe33a49598566727552909.png)

## Sample Output

```
9 45 1647 10
12 17 9897 10
1 20 3688 8
15 40 6018 7
19 20 7651 6
11 40 7587 5
10 20 504 5
18 40 3312 3
20 17 5689 3
5 45 6020 2
14 40 5408 1
```

## Explanation

The data for wands of *age 45* (code 1): ![](images/85fa1efaf7892b604e9618bb0d33b9ff1c8a6c4a4787238b4116f96a16b12626.png)

* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)

The data for wands of *age 40* (code 2): ![](images/c2bae20b8195ff9b2fa063eb7212f6960bb9ed22c8e5fc9436c45af7c51af92b.png)

* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)

The data for wands of *age 20* (code 4): ![](images/fd9e25abc2972ec4ec9e1f643acffd353b2522c1c36eeeb1be19fe84457d424b.png)

* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)

The data for wands of *age 17* (code 5): ![](images/78436a9930367c7422d5d3d181fc180b56ef98e51b517178918c9d170caa4900.png)

* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
* The minimum number of galleons needed for [formula on the original problem](https://www.hackerrank.com/challenges/harry-potter-and-wands/problem)
