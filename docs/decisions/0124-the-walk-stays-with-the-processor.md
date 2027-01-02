---
title: The rows are on the GPU, the optimizer's few numbers with the processor
domain: The examples
status: accepted
date: 2026-12-26
---

## Context

A model that learns has two kinds of numbers. The rows are many, and are read a few times in each step. The optimizer's are few, one for each coefficient, and it looks at them all the time: some twenty small products in a step, each with an answer that the program needs before the next. On a GPU each of those answers is a wait. scikit-learn does the same with PyTorch: the loss and its slopes are computed on the GPU, and SciPy walks on the processor.

The second matter is `float32`. Near the lowest point a step lowers the loss by less than its last digit, so the walk believes that it has arrived. With uneven columns it was still a tenth away.

## Decision

- **An example keeps its rows where the caller put them, and its optimizer on `bkCpu`.** The coefficients go to the rows with `to`, and the loss comes back with its slopes in one array, so that a look is one wait. On the CPU backend `to` does nothing.
- **In `float32`, when the loss after a step is within 16 units of its last digit of the loss before, its change is taken from the slopes** at the two ends of the step: their mean, times the length. In `float64` the steps are still SciPy's, all of them.

## Consequences

- The next model with an optimizer follows the first rule.
- In `float32` the number of steps can differ from SciPy's. What is held is the distance from the lowest point (`tests/test_half_the_digits.nim`).
- A backend can say how its arrays go to the CPU backend and come from it without passing through `Values` (`gpuToCpu`, `gpuFromCpu`), which made the trip short enough.
