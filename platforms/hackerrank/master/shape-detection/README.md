# Shape Detection

[Original problem](https://www.hackerrank.com/challenges/shape-detection)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>You are provided images which contain colored shapes on backgrounds which are quite uniform in color and texture. Your task is to identify whether the shape in the picture is a triangle, box, circle or ellipse. A shape which is identified as either a square or a rectangle is considered as a box.  </p>
<p><img alt="" src="https://s3.amazonaws.com/hr-testcases/1680/assets/shapes.png" title=""/></p>
<p><strong>Input Format</strong> <br/>
A 2D Grid of pixel values will be provided (in regular text format through STDIN), which represent the pixel wise values from the images (which were originally in JPG or PNG formats). <br/>
Each pixel will be represented by three comma separated values in the range 0 to 255 representing the <strong>Blue, Green and Red</strong> components respectively. The will be a space between successive pixels in the same row.  </p>
<p><strong>Input Constraints</strong> <br/>
None of the original JPG or PNG images exceeded 10kB in size.
The 2D grids of pixels representing these images will not exceed 1MB.  </p>
<p><strong>Sample Input</strong> </p>
<p>This is for the purpose of explanation only. The real inputs will be much larger than this.  </p>
<pre><code>0,0,200 0,0,10 10,0,0
90,90,50 90,90,10 255,255,255
100,100,88 80,80,80 15,75,255  
</code></pre>
<p>The above is an image represented by 3x3 pixels. For each pixel the Blue, Green and Red values are provided, separated by commas.
 The top left pixel has (Blue=0,Green=0,Red=200). The top-right pixel has (Blue=10,Green=0,Red=0). The bottom-right pixel has (Blue=15,Green=75,Red=255). The bottom-left pixel has (Blue=100,Green=100, Red=88). </p>
<p><strong>Output Format</strong> <br/>
 Just one word: 'triangle', 'box', 'circle' or 'ellipse'. Do NOT include the single quote marks.    </p>
<p><strong>Sample Output</strong>  (Please note that the sample input shown above does not actually contain a box!)  </p>
<pre><code> box  
</code></pre>
<p><strong>A Note on the Test Cases and Sample Tests</strong> </p>
<p>The test cases have been generated from the fifteen images shown in the picture at the top. The two test cases which run as sample test cases when you compile and test, are based on images 01, 07 and 13 respectively.  </p>
<p>Libraries available in our Machine Learning/Real Data challenges will be enabled for this contest and are listed <a href="http://www.hackerrank.com/environment">here</a>. Please note, that occasionally, a few functions or modules might not work in the constraints of our infrastructure. For instance, some modules try to run multiple threads (and fail). So please try importing the library and functions and cross checking if they work in our online editor in case you plan to develop a solution locally, and then upload to our site. </p></div></div></div></div>
