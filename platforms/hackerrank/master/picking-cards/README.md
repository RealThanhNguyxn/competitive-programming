# Picking Cards

[Original problem](https://www.hackerrank.com/challenges/picking-cards)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>There are N cards on the table and each has a number between 0 and N. Let us denote the number on the i<sup>th</sup> card by c<sub>i</sub>. You want to pick up all the cards. The i<sup>th</sup> card can be picked up only if at least c<sub>i</sub> cards have been picked up before it. (As an example, if a card has a value of 3 on it, you can't pick that card up unless you've already picked up 3 cards previously) In how many ways can all the cards be picked up?</p>
<p><strong>Input Format</strong> <br/>
The first line contains the number of test cases T. T test cases follow. Each case contains an integer N on the first line, followed by integers c<sub>1</sub>,..c<sub>i</sub>,...,c<sub>N</sub> on the second line.</p>
<p><strong>Output Format</strong> <br/>
Output T lines one corresponding to each test case containing the required answer for the corresponding test case. As the answers can be very big, output them modulo 1000000007.</p>
<p><strong>Constraints:</strong> <br/>
1 &lt;= T &lt;= 10 <br/>
1 &lt;= N &lt;= 50000 <br/>
0 &lt;= c<sub>i</sub> &lt;= N</p>
<p><strong>Sample Input:</strong> </p>
<pre><code>3  
3  
0 0 0  
3  
0 0 1  
3  
0 3 3
</code></pre>
<p><strong>Sample Output:</strong> </p>
<pre><code>6  
4  
0
</code></pre>
<p><strong>Sample Explanations:</strong></p>
<p>For the first case, the cards can be picked in any order, so there are 3! = 6 ways. <br/>
For the second case, the cards can be picked in 4 ways: {1,2,3}, {2,1,3}, {1,3,2}, {2,3,1}.  <br/>
For the third case, no cards can be picked up after the first one, so there are 0 ways to pick up all cards.</p></div></div></div></div>
