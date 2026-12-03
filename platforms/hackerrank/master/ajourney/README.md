# Journey to Mars

[Original problem](https://www.hackerrank.com/challenges/ajourney)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>Elon Musk has succesfully built an automated staircase from Earth to Mars. Many people want to go to Mars, but that's not possible due to limited capacity of the staircase and logistics involved. Hence, Elon asks interested candidates to solve a tough challenge. If they solve it, they get a chance to visit Mars, otherwise not. Sam is highly interested in going to Mars. Can you help him solve the challenge? <br/><br/>
The staircase has N steps. One can either go step by step, or at each step, can take a jump of at most N steps. </p>
<p>Elon is interested to know the number of ways in which you can go to Mars. Since the number of steps in stairs can be insanely large, Elon is only interested in the first and the last K digits of number of ways from which he can compute the actual answer with his algorithm.
<br/><br/>
<strong>Input Format</strong><br/>
   First line is an integer T that denotes the number of test cases.<br/>
   Next T lines contain 2 integers each, N and K.</p>
<p><strong>Output Format</strong><br/>
  T lines. Each line corresponds to one of the test cases and contains the sum of numbers which are formed by first K digit and last K digits of number of ways.</p>
<p><strong>Constraints</strong></p>
<pre><code>1&lt;=T&lt;=1000
1&lt;=N&lt;=10^9
1&lt;=K&lt;=9
</code></pre>
<p>If S is the number of ways in which one can climb the staircase, then 
the number of digits in S is greater or equal to the K.</p>
<p><strong>Sample Input</strong></p>
<pre><code>2
10 2 
12 1
</code></pre>
<p><strong>Sample Output</strong></p>
<pre><code>63
10
</code></pre>
<p>If there are 10 steps, let's call the number of ways in which one can go is 
S</p>
<p>let S be of the form wxyz. </p>
<p>So, summing wx + yz gives 63.</p></div></div></div></div>
