# Occupations

[Original problem](https://www.hackerrank.com/challenges/occupations)

- **Difficulty:** Medium

[Pivot](https://en.wikipedia.org/wiki/Pivot_table) the *Occupation* column in **OCCUPATIONS** so that each *Name* is sorted alphabetically and displayed underneath its corresponding *Occupation*. The output should consist of four columns (*Doctor*, *Professor*, *Singer*, and *Actor*) in that specific order, with their respective names listed alphabetically under each column.

**Note:** Print **NULL** when there are no more names corresponding to an occupation.

## Input Format

The **OCCUPATIONS** table is described as follows:

![](images/e9942ee8d757ea2faf1db00b620677b3bf17f37e70068fa30a908ea9fa650f3f.png)

*Occupation* will only contain one of the following values: **Doctor**, **Professor**, **Singer** or **Actor**.

## Sample Input

![](images/dfd37d6562b527731381507bb4b326426dc20d6c71ba0388b719444facdaa7af.png)

## Sample Output

```
Jenny    Ashley     Meera  Jane
Samantha Christeen  Priya  Julia
NULL     Ketty      NULL   Maria
```

## Explanation

The first column is an alphabetically ordered list of Doctor names.   
The second column is an alphabetically ordered list of Professor names.   
The third column is an alphabetically ordered list of Singer names.   
The fourth column is an alphabetically ordered list of Actor names.   
The empty cell data for columns with less than the maximum number of names per occupation (in this case, the Professor and Actor columns) are filled with **NULL** values.
