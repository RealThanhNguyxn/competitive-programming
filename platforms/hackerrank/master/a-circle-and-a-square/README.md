# A Circle and a Square

[Original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square)

- **Difficulty:** Medium

In this challenge, you must implement part of a [raster graphics](https://en.wikipedia.org/wiki/Raster_graphics) editor that takes the coordinates of a circle and a square as input and draws them as filled-in shapes on a rectangular canvas.

---

The rectangular canvas consists of uniformly sized square pixels, and is $w$ pixels wide, and $h$ pixels high. Each point on the canvas belongs to a pixel, the intersection of two pixels has zero area, and each pixel is completely contained within the canvas.

The [Cartesian coordinate system](https://en.wikipedia.org/wiki/Cartesian_coordinate_system) set up in the following way:

* Point $(0, 0)$ is the center of the top-left pixel of the canvas.
* Point $(w - 1, 0)$ is the center of the top-right pixel of the canvas.
* Point $(0, h - 1)$ is the center of the bottom-left pixel of the canvas.
* Point $(w - 1, h - 1)$ is the center of the bottom-right pixel of the canvas.

Thus, all pixel centers have integer coordinates and if the center of a pixel has coordinates $(x_c, y_c)$, then point $(x, y)$ belongs to the pixel if and only if $x \in [x_c-0.5,x_c+0.5]$ and $y \in [y_c-0.5,y_c+0.5]$. The two shapes should be drawn like so:

* The *circle* is centered at the integer coordinates $(x_{circle}, y_{circle})$ and has non-negative integer radius $r$. A pixel should be *black* as a part of the circle if and only if the Euclidean distance from the pixel's center to the center of the circle is *not* greater than $r$.

![image](images/0510cf6088be9a1390cadf955c66f524b8a1ba1eb3cd96da966390026eb0c9db.png)

* The *square* is defined by the integer coordinates of two of its opposite corners $(x_1, y_1)$ and $(x_3, y_3)$. A pixel should be *black* as a part of the square if and only if its center falls within the square or along its border. The coordinates of different corners of the square do not coincide.

![image](images/7f215ca298dfc631065830c761b468fd44c20c81bedd182d4ef681c4f312f39b.png)

Given $h$, $w$, and the definition of the circle and the square, print a raster image of the canvas where each character is either a `.` (denoting a *white* pixel outside of both shapes) or a `#` (denoting a *black* pixel that's part of a shape).

**Note:** The first pixel of the first line of output should correspond to the top-left corner of the canvas.

## Input Format

The first line contains two space-separated integers describing the respective values of $w$ (canvas width) and $h$ (canvas height).   
The second line contains three space-separated integers describing the respective values of $x_{circle}$, $y_{circle}$, and $r$ defining a circle with radius $r$ centered at $(x_{circle}, y_{circle})$.   
The third line contains four space-separated integers describing the respective values of $x_1, y_1, x_3, y_3$ defining a square with opposite corners at $(x_1, y_1)$ and $(x_3, y_3)$.

## Constraints

* $10 \le w, h \le 100$
* $-100 \le x_{circle}, y_{circle}, x_1, y_1, x_3, y_3 \le 200$
* $0 \le r \le 100$

## Output Format

Print $h$ lines where each line contains $w$ characters. Each character must be either a `.` (to denote a white pixel) or a `#` (to denote a black pixel). The first pixel of the first line of output corresponds to the top-left corner of the canvas.

## Sample Input 0

```
20 16
9 6 5
16 14 8 14
```

## Sample Output 0

```
....................
.........#..........
......#######.......
.....#########......
.....#########......
.....#########......
....###########.....
.....#########......
.....#########......
.....#########......
......#######.......
.........#.###......
..........#####.....
.........#######....
........#########...
.........#######....
```

## Explanation 0

![image](images/9e939a3f265d171c51ac2b49270cb0bf9bada1c0cc69a4c80700de20713b86e8.png)

The canvas has [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem) rows and [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem) columns. The circle has radius [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem) and is centered at point [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem). The square has opposite corners located at points [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem) and [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem) and, as you can see, is rotated at an angle with its third corner at point [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem) (note that its fourth corner is outside the canvas boundary). In addition, the circle and the square overlap at point [formula on the original problem](https://www.hackerrank.com/challenges/a-circle-and-a-square/problem).
