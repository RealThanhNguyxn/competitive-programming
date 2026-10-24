# Dãy con tăng dài nhất (bản dễ)

[Original problem](https://oj.vnoi.info/problem/liq)

Cho một dãy số nguyên gồm ~N~ phần tử ~A\_1, A\_2, \dots,A\_N~.

Biết rằng dãy con tăng đơn điệu là ~1~ dãy ~A\_{i\_{1}}, \dots, A\_{i\_{k}}~
thỏa mãn ~i\_{1} < i\_{2} < \dots < i\_{k}~ và
~A\_{i\_{1}} < A\_{i\_{2}} < \dots < A\_{i\_{k}}~. Hãy cho biết dãy con tăng
đơn điệu dài nhất của dãy này có bao nhiêu phần tử?

#### Input

* Dòng ~1~ gồm ~1~ số nguyên là số ~N (1 \le N \le 1000)~.
* Dòng thứ ~2~ ghi ~N~ số nguyên
  ~A\_1, A\_2, \dots, A\_N (1 \le A\_i \le 10000)~.

#### Output

Ghi ra độ dài của dãy con tăng đơn điệu dài nhất.

#### Sample Input

```
6
1 2 5 4 6 2
```

#### Sample Output

```
4
```

#### Note

Dãy con dài nhất là dãy ~A\_1 = 1 < A\_2 = 2 < A\_4 = 4 < A\_5 = 6~, độ dài
dãy này là ~4~.

Download test và solution tại
[đây.](https://github.com/leduythuccs/VOJ-rebuild-discord-bot/blob/master/statement_resources/liq.zip)
