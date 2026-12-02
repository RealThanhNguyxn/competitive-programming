# Diwali Lights

[Original problem](https://www.hackerrank.com/challenges/diwali-lights)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>On the eve of <a href="https://en.wikipedia.org/wiki/Diwali">Diwali</a>, Hari is decorating his house with a serial light bulb set. The serial light bulb set has N bulbs placed sequentially on a string which is programmed to change patterns every second. If at least one bulb in the set is on at any given instant of time, how many different patterns of light can the serial light bulb set produce? </p>
<p>Note: Lighting two bulbs *-* is different from **- </p>
<p><strong>Input Format</strong> <br/>
The first line contains the number of test cases T, T lines follow. <br/>
Each line contains an integer N, the number of bulbs in the serial light bulb set. </p>
<p><strong>Output Format</strong> <br/>
Print the total number of patterns modulo 10<sup>5</sup></p>
<p><strong>Constraints</strong> <br/>
1 &lt;= T &lt;= 1000 <br/>
0&lt; N &lt; 10<sup>4</sup></p>
<p><strong>Sample Input</strong></p>
<pre><code>2
1
2
</code></pre>
<p><strong>Sample Output</strong></p>
<pre><code>1
3
</code></pre>
<p><strong>Explanation</strong></p>
<p>Case 1: 1 bulb can be lit in only 1 way. <br/>
Case 2: 2 bulbs can be lit in -*, *-, ** i.e. 3 ways. </p></div></div></div></div>
