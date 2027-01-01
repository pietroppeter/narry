<!-- What this post says, in short, for agents and for whoever rewrites it. -->
# Watch a line learn to separate points

```yaml
did:
  - {kind: added, part: posts, what: "A logistic regression that learns in the page, one step at a time"}
```

## Point

A logistic regression written with narry learns to separate two kinds of points on a board in the browser, one step of gradient descent at a time. The post explains the step, its length, and why learning never ends when a line can get every point right.

## Facts

- The learning is four lines of narry. With three more columns (the squares and the product of the coordinates) the same lines draw a closed curve.
- On two overlapping clouds, 28 points in all, our weights agree with scikit-learn 1.10.0 to six decimals, when it adds no penalty and we walk until the slope is a billionth. At the usual stop (slope under 0.0001) one weight is still 0.008 away. 6 points stay on the wrong side.
- With its defaults scikit-learn adds a penalty on large weights, and finds another line.
- Steps until rest: 4,159 with length 0.1, 414 with 1, 39 with 10. With 20 the line jumps between two places for ever.
- With *across* measured in units ten times smaller, the best of five lengths needs 450 steps; a hundred times smaller, none rests within 20,000. So columns are brought to one size before learning.
- Once a line has every point on its side, larger weights always lower the surprise, so there is no lowest place. The line turns towards the middle of the widest street (theorem of Soudry and others, 2018), as slowly as one over the logarithm of the steps: 6.5° from step 1,000 to 10,000, 3.1° from there to 100,000.
- The textbook's loss gives `nan` from about step 26,600: at a score of 40, `1 - p` is 0, and 0 times infinity is not a number. `logaddexp` avoids it. The steps do not use the loss, so the line is not harmed.
- Time for a step, in microseconds, on 28 points: narry 4.1, plain loops 0.3, NumPy 8.5. On 28,000: 309, 222, 143. On many points narry takes 2.2 times NumPy's time.
- Nothing changes in `src/`. `w -= step` fails on a backend that cannot be written to; `w = w - step` runs on every backend.

## Terms

- **Surprise** (log loss): minus the logarithm of the chance given to the true kind, averaged over the points.
- **Weights**: the three numbers of a line; **score**: zero on the line.
- **Gradient**: how the surprise changes with each weight.
- **Widest street**: the widest empty strip between two clouds.

## Not known

- The theorem was read, not proved. After 100,000 steps the line is still 1.7° from the middle of the street, and the rest would take far more steps.
- What happens for each length of step over 20 was left as a side quest.

## Links

- The theorem: https://arxiv.org/abs/1710.10345
- `learn.nim`, `check.nim`, `measured.json`, here
- docs/devlog/two_ways_from_here.nim, docs/devlog/how_array_formulas_are_written.nim
