# Isosceles Triangles

[Original problem](https://www.hackerrank.com/challenges/isosceles-triangles)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p><a href="http://sevenkplus.com/">Sevenkplus</a> has a regular polygon. Each vertex of the polygon has a color, either white or black. Sevenkplus wants to count the number of isosceles triangles whose vertices are vertices of the regular polygon and have the same color.  </p>
<p><strong>Input Format</strong> <br/>
The first line contains an integer T. T testcases follow. <br/>
For each test case, there is only one line, which consists of a 01-string with length &gt;= 3. Number of vertices <code>n</code> of the regular polygon equals length of the string. The string represents color of vertices in clockwise order. <code>0</code> represents white and <code>1</code> represents black. </p>
<p><strong>Output Format</strong> <br/>
For each test case, output one line in the format <code>Case #t: ans</code>, where <code>t</code> is the case number (starting from 1), and <code>ans</code> is the answer. </p>
<p><strong>Constraints</strong> <br/>
Sum of all n in the input &lt;= 10^6.  </p>
<p><strong>Sample Input</strong></p>
<pre><code>5
001
0001
10001
111010
1101010
</code></pre>
<p><strong>Sample Output</strong></p>
<pre><code>Case 1: 0
Case 2: 1
Case 3: 1
Case 4: 2
Case 5: 3
</code></pre>
<p><strong>Explanation</strong></p>
<p>In case 5, indices of vertices of the three monochromatic isosceles triangles are (0,3,5), (1,3,5) and (2,4,6) (assuming indices start from 0). </p>
<p><strong>Timelimits</strong> <br/>
Timelimits for this challenge is given <a href="https://www.hackerrank.com/environment">here</a></p></div></div></div></div>
