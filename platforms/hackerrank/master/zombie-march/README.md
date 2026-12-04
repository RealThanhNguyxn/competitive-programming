# Zombie March***

[Original problem](https://www.hackerrank.com/challenges/zombie-march)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>Zombies have placed themselves at every junction in Bucharest. Each junction 'i' initially has a presence of ai number of zombies. Every timestep, each zombie randomly chooses one of its neighboring junctions and walks towards it. Each neighboring junction is choosen by the zombie with an equal probability. In order to safegaurd the citizens of Bucharest we need to find out the expected number of zombies at every junction after 'k' timesteps. </p>
<p>The network of Bucharest is given as an edge list.  </p>
<p><strong>Input Format</strong> </p>
<ul>
<li>t - the number of test cases. 't' cases follow.</li>
<li>n, m, k - 'n' junctions (nodes) in Bucharest, 'm' roads (edges) and 'k' time steps. </li>
<li>This is followed by m lines containing 1 edge on each line. Each edge is denoted by 2 integers representing the nodes it connects, which can range from 0 to n-1.  All the edges are bidirectional. A node cannot connect itself. </li>
<li>This is followed by n lines, where the i<sup>th</sup> line contains the initial number of Zombies at the location ai.</li>
</ul>
<p><strong>Output Format</strong> <br/>
Output the number of zombies (rounded of to its nearest integer) in the 5 most highly populated junctions after 'k' timesteps.</p>
<p><strong>Constraints</strong> <br/>
1&lt;=t&lt;=5</p>
<p>5&lt;=n&lt;=100000</p>
<p>1&lt;=m&lt;= 200000</p>
<p>1&lt;=k&lt;=10000000</p>
<p>1&lt;=ai&lt;=1000</p>
<p><strong>Sample Input</strong> </p>
<p>1</p>
<p>10 18 100</p>
<p>0 8 </p>
<p>0 5 </p>
<p>1 2 </p>
<p>1 5 </p>
<p>2 8 </p>
<p>2 4 </p>
<p>2 5 </p>
<p>2 6 </p>
<p>3 5 </p>
<p>4 8 </p>
<p>4 6 </p>
<p>4 7 </p>
<p>5 8 </p>
<p>5 9 </p>
<p>6 8 </p>
<p>6 9 </p>
<p>7 9 </p>
<p>8 9 </p>
<p>1</p>
<p>1</p>
<p>1</p>
<p>1</p>
<p>1</p>
<p>1</p>
<p>1</p>
<p>1</p>
<p>1</p>
<p>1</p>
<p><strong>Sample Output</strong> <br/>
2 2 1 1 1</p></div></div></div></div>
