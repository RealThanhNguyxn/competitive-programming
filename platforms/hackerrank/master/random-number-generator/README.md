# Random number generator

[Original problem](https://www.hackerrank.com/challenges/random-number-generator)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p><strong>Random number generator</strong></p>
<p>There is an ideal random number generator, which given a positive integer M can generate any <strong>real number</strong> between 0 to M, and <a href="http://en.wikipedia.org/wiki/Probability_density_function">probability density function</a> is uniform in [0, M].</p>
<p>Given two numbers A and B and we generate <em>x</em> and <em>y</em> using the random number generator with uniform probability density function [0, A] and [0, B] respectively,  what's the probability that x + y is less than C? where C is a positive integer.</p>
<p><strong>Input Format</strong></p>
<p>The first line of the input is an integer N, the number of test cases.</p>
<p>N lines follow. Each line contains 3 positive integers A, B and C.</p>
<p><strong>Constraints</strong></p>
<p>All the integers are no larger than 10000.</p>
<p><strong>Output Format</strong></p>
<p>For each output, output a fraction that indicates the probability. The greatest common divisor of each pair of numerator and denominator should be 1.</p>
<p><strong>Sample Input</strong></p>
<pre><code>3
1 1 1
1 1 2
1 1 3
</code></pre>
<p><strong>Sample Output</strong></p>
<pre><code>1/2
1/1
1/1
</code></pre></div></div></div></div>
