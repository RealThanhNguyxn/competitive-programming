# Mathematical Expectation

[Original problem](https://www.hackerrank.com/challenges/mathematical-expectation)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
.MathJax_SVG_LineBox {display: table!important}
.MathJax_SVG_LineBox span {display: table-cell!important; width: 10000em!important; min-width: 0; max-width: none; padding: 0; border: 0; margin: 0}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>Let's consider a random permutation p<sub>1</sub>, p<sub>2</sub>, ..., p<sub>N</sub> of numbers 1, 2, ..., N and calculate the value F=(X<sub>2</sub>+...+X<sub>N-1</sub>)<sup>K</sup>, where X<sub>i</sub> equals 1 if one of the following two conditions holds: p<sub>i-1</sub> &lt; p<sub>i</sub> &gt; p<sub>i+1</sub> or p<sub>i-1</sub> &gt; p<sub>i</sub> &lt; p<sub>i+1</sub> and X<sub>i</sub> equals 0 otherwise. What is the expected value of F?</p>
<p><strong>Input Format:</strong> <br/>
The first line contains two integers K and N.</p>
<p><strong>Output Format:</strong> <br/>
Print the expected value of F as an irreducible fraction p / q. Follow sample input for more clarification.</p>
<p><strong>Constraints:</strong> <br/>
1000 &lt;= N &lt;= 10<sup>9</sup> <br/>
1 &lt;= K &lt;= 5</p>
<p><strong>Sample input</strong> </p>
<pre><code>1 1000
</code></pre>
<p><strong>Sample Output</strong> </p>
<pre><code>1996 / 3
</code></pre></div></div></div></div>
