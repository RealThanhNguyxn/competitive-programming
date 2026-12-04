# Palindromes

[Original problem](https://www.hackerrank.com/challenges/palindromes)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
.MathJax_SVG_LineBox {display: table!important}
.MathJax_SVG_LineBox span {display: table-cell!important; width: 10000em!important; min-width: 0; max-width: none; padding: 0; border: 0; margin: 0}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>Given a string, you keep swapping any two characters in the string randomly till the string becomes a palindrome. What is the <a href="http://en.wikipedia.org/wiki/Expected_value">expected number</a> of swaps you will make? There will always be at least one palindrome which can be formed with the letters of the given string.</p>
<p><strong>Input:</strong> <br/>
The first line contains the number of test cases T. Each of the next T lines contains a string each.</p>
<p><strong>Output:</strong> <br/>
Output T lines containing the answer for the corresponding test case. Print the answer correct to 4 decimal places.</p>
<p><strong>Constraints:</strong> <br/>
T &lt;= 10000 <br/>
The length of the string will be at most 8 characters. <br/>
The string will consist of only lower-case letters 'a'-'z'.</p>
<p><strong>Sample Input:</strong> </p>
<pre><code>4  
b  
bb  
abb  
cbaabbb
</code></pre>
<p><strong>Sample Output:</strong> </p>
<pre><code>0.0000  
0.0000  
3.0000  
59.3380
</code></pre>
<p><strong>Explanation:</strong></p>
<p>For the first two cases, the string is already a palindrome so no swaps are needed.</p>
<p>For the third case, there are 3 possible swaps. The string will become "bab","bba" or remain "abb" with 1/3rd probability each. It's easy to see that the expected number of swaps needed is 3.0000</p>
<p>For the last case, the answer is 59.337962..., which should be printed as 59.3380</p></div></div></div></div>
