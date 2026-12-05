# POS Tagging #2

[Original problem](https://www.hackerrank.com/challenges/nlp-pos-tagging-2)

- **Difficulty:** Medium

You are provided with the POS-tagged version of a sentence. The tags that are used are the most commonly used standard from the Pen Tree Tagset.

Your task is to fill in the missing tags which have been replaced by question marks.
The missing tags will be restricted to the set of tags which you already see in the POS tagged version of this sentence.   
If there are two question marks (??), it indicates a 2-letter tag (CC, JJ, NN etc.).   
If there are three question marks (???), it indicates a 3-letter tag (NNP, PPS, VBP).

```
People/NNS continue/VBP to/TO inquire/VB the/DT reason/?? for/IN the/DT race/NN for/IN outer/JJ space/??
```

In the plain-text box below, submit the sentence, as is, with only the question marks filled in appropriately and nothing else changed.

For example, your answer may look like this (This is **not** the correct answer):

```
People/NNS continue/VBP to/TO inquire/VB the/DT reason/TO for/IN the/DT race/NN for/IN outer/JJ space/TO
```
