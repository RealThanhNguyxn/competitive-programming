# New Companies

[Original problem](https://www.hackerrank.com/challenges/the-company)

- **Difficulty:** Medium

Amber's conglomerate corporation just acquired some new companies. Each of the companies follows this hierarchy: ![](images/f4e585cc6a2c5e841ed2aa3441ed997dc74b3e1f781becd281b03c4cad3cf9a7.png)

Given the table schemas below, write a query to print the *company\_code*, *founder* name, total number of *lead* managers, total number of *senior* managers, total number of *managers*, and total number of *employees*. Order your output by ascending *company\_code*.

**Note:**

* The tables may contain duplicate records.
* The *company\_code* is string, so the sorting should not be **numeric**. For example, if the *company\_codes* are *C\_1*, *C\_2*, and *C\_10*, then the ascending *company\_codes* will be *C\_1*, *C\_10*, and *C\_2*.

---

## Input Format

The following tables contain company data:

* *Company:* The *company\_code* is the code of the company and *founder* is the founder of the company. ![](images/ea404d501e5261474ed24de272275c62406ac6185f13c2900fa8254d1b26c27d.png)
* *Lead\_Manager:* The *lead\_manager\_code* is the code of the lead manager, and the *company\_code* is the code of the working company. ![](images/e37fb50dd1de3ffe7a1ac59fca6f9b93ecb6323b3010548c354e518b1ba52bbf.png)
* *Senior\_Manager:* The *senior\_manager\_code* is the code of the senior manager, the *lead\_manager\_code* is the code of its lead manager, and the *company\_code* is the code of the working company. ![](images/83083dbfd15aa1a0688337816eb1615ea5e2ead1fc7bcfaee5258025e2564496.png)
* *Manager:* The *manager\_code* is the code of the manager, the *senior\_manager\_code* is the code of its senior manager, the *lead\_manager\_code* is the code of its lead manager, and the *company\_code* is the code of the working company. ![](images/7cad0bda46f108bfc47493239851ef99c7da9d0bac9ef08b4c51ba8fa2a6e8f7.png)
* *Employee:* The *employee\_code* is the code of the employee, the *manager\_code* is the code of its manager, the *senior\_manager\_code* is the code of its senior manager, the *lead\_manager\_code* is the code of its lead manager, and the *company\_code* is the code of the working company. ![](images/0111bea7bc5b5c50cddf6b2aa7e8e9b82a995c3a3ead878b11ca7fbe15b9e069.png)

---

## Sample Input

*Company* Table: ![](images/2d7f15f6a4ea16f74a57933bec74bc9d167bb993d3e55f1c18c80526f2dee017.png)
*Lead\_Manager* Table: ![](images/ca4ecc0656772d8e06e6b0062e3c575b286b1fdc96e0a91e6169618aa9d99041.png)
*Senior\_Manager* Table: ![](images/35eac61fa46bb32edaf034b3349af886cb99ab79ae1e096f90c331d9cbfa40c3.png)
*Manager* Table: ![](images/c2741d8c1b431a95f24e23a120cd1983171ea3ed30fd9addc8ea1883abdccc89.png)
*Employee* Table: ![](images/b2821741d7cf51d7b6eec0c3b8b6c28996c37bde15729ead15b36e67617489f3.png)

## Sample Output

```
C1 Monika 1 2 1 2
C2 Samantha 1 1 2 2
```

## Explanation

In company *C1*, the only lead manager is *LM1*. There are two senior managers, *SM1* and *SM2*, under *LM1*. There is one manager, *M1*, under senior manager *SM1*. There are two employees, *E1* and *E2*, under manager *M1*.

In company *C2*, the only lead manager is *LM2*. There is one senior manager, *SM3*, under *LM2*. There are two managers, *M2* and *M3*, under senior manager *SM3*. There is one employee, *E3*, under manager *M2*, and another employee, *E4*, under manager, *M3*.
