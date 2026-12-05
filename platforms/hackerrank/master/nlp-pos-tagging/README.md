# POS Tagging #1

[Original problem](https://www.hackerrank.com/challenges/nlp-pos-tagging)

<div class="challenge-body-html"><div class="challenge_problem_statement"><div class="msB challenge_problem_statement_body"><div class="hackdown-content"><style id="MathJax_SVG_styles">.MathJax_SVG_Display {text-align: center; margin: 1em 0em; position: relative; display: block!important; text-indent: 0; max-width: none; max-height: none; min-width: 0; min-height: 0; width: 100%}
.MathJax_SVG .MJX-monospace {font-family: monospace}
.MathJax_SVG .MJX-sans-serif {font-family: sans-serif}
.MathJax_SVG {display: inline; font-style: normal; font-weight: normal; line-height: normal; font-size: 100%; font-size-adjust: none; text-indent: 0; text-align: left; text-transform: none; letter-spacing: normal; word-spacing: normal; word-wrap: normal; white-space: nowrap; float: none; direction: ltr; max-width: none; max-height: none; min-width: 0; min-height: 0; border: 0; padding: 0; margin: 0}
.MathJax_SVG * {transition: none; -webkit-transition: none; -moz-transition: none; -ms-transition: none; -o-transition: none}
.mjx-svg-href {fill: blue; stroke: blue}
</style><svg style="display: none;"><defs id="MathJax_SVG_glyphs"></defs></svg><p>You are provided with the POS-tagged version of a sentence. The tags that are used are the most commonly used standard from the Pen Tree Tagset. </p>
<p>Your task is to fill in the missing tags which have been replaced by question marks.
The missing tags will be restricted to the set of tags which you already see in the POS tagged version of this sentence. <br/>
If there are two question marks (??), it indicates a 2-letter tag (CC, JJ, NN etc.). <br/>
If there are three question marks (???), it indicates a 3-letter tag (NNP, PPS, VBP).  </p>
<pre><code>The/DT planet/NN Jupiter/NNP and/CC its/PPS moons/NNS are/VBP in/IN effect/NN a/DT minisolar/JJ system/?? ,/, and/CC Jupiter/NNP itself/PRP is/VBZ often/RB called/VBN a/DT star/?? that/IN never/RB caught/??? fire/NN ./.
</code></pre>
<p>In the plain-text box below, submit the sentence, as is, with only the question marks filled in appropriately and nothing else changed.  </p>
<p>For example, your answer may look like this (This is <strong>not</strong> the correct answer): </p>
<pre><code>The/DT planet/NN Jupiter/NNP and/CC its/PPS moons/NNS are/VBP in/IN effect/NN a/DT minisolar/JJ system/CC ,/, and/CC Jupiter/NNP itself/PRP is/VBZ often/RB called/VBN a/DT star/CC that/IN never/RB caught/NNP fire/NN ./.
</code></pre></div></div></div></div>
