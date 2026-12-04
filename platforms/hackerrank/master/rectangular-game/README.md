# Rectangular Game

[Original problem](https://www.hackerrank.com/challenges/rectangular-game)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>You are given an infinite 2-d grid with the bottom left cell referenced as (1,1). All the cells contain a value of zero initially. Let's play a game?  </p>
<p>The game consists of <strong>N</strong> steps wherein each step you are given two integers <strong>a</strong> and <strong>b</strong>. The value of each of the cells in the co-ordinate (u, v) satisfying 1 ≤ u ≤ a and 1 ≤ v ≤ b, is increased by 1. After <strong>N</strong> such steps, if <strong>X</strong> is the largest number amongst all the cells in the rectangular board, can you print the number of <strong>X</strong>'s in the board?</p>
<p><strong>Input Format</strong> <br/>
The first line of input contains a single integer N. N lines follow. <br/>
Each line contains two integers a and b separated by a single space.  </p>
<p><strong>Output Format</strong> <br/>
Output a single integer - the number of X's. </p>
<p><strong>Constraints</strong> <br/>
1 ≤ N ≤ 100 <br/>
1 ≤ a ≤ 10<sup>6</sup> <br/>
1 ≤ b ≤ 10<sup>6</sup></p>
<p><strong>Sample Input</strong> </p>
<pre><code>3
2 3
3 7
4 1
</code></pre>
<p><strong>Sample Output</strong> </p>
<pre><code>2
</code></pre>
<p><strong>Explanation</strong></p>
<p>Assume that the following board corresponds to cells (i, j) where 1 ≤ i ≤ 4 and 1 ≤ j ≤ 7.</p>
<p>At the beginning board is in the following state:</p>
<pre><code>0 0 0 0 0 0 0
0 0 0 0 0 0 0
0 0 0 0 0 0 0
0 0 0 0 0 0 0 
</code></pre>
<p>After the first step we will obtain:</p>
<pre><code>0 0 0 0 0 0 0
0 0 0 0 0 0 0
1 1 1 0 0 0 0
1 1 1 0 0 0 0 
</code></pre>
<p>After the second step we will obtain:</p>
<pre><code>0 0 0 0 0 0 0
1 1 1 1 1 1 1
2 2 2 1 1 1 1
2 2 2 1 1 1 1 
</code></pre>
<p>Finally, after the last step we will obtain:</p>
<pre><code>1 0 0 0 0 0 0
2 1 1 1 1 1 1
3 2 2 1 1 1 1
3 2 2 1 1 1 1 
</code></pre>
<p>So, the maximum number is 3 and there are exactly two cells which correspond to 3. Hence 2.  </p></div></div></div></div>
