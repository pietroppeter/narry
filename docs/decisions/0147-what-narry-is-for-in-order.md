---
title: What narry is for, in order
domain: The design of the library
status: accepted
date: 2027-01-01
---

## Context

The goals of narry stood in its decision records one by one, in no order. The post [How to describe the architecture of narry](../devlog/does-c4-fit-a-library/) read five of them there and asked Pietro which matters most, because an order helps when two goals pull apart. Wide registers, for example, made the matrix product faster for about 200 lines that are tied to one kind of processor (decision 0096): fast against small.

## Decision

Pietro said yes to these five, in this order, and made the last more precise:

1. **The numbers are right**: the same as NumPy's (decision 0004).
2. **One source** runs on Nim 2, on Nimony and in a web page (decisions 0002 and 0008).
3. **An array can move to another backend**, and the formulas stay as they are (decision 0015).
4. **Our own backends are small** and need no package (decision 0088).
5. **It is fast enough, not necessarily the fastest** (decision 0088). It may happen to be the fastest.

## Consequences

- When two goals pull apart, the one higher in the list wins, unless a record says why not in that case. Decision 0096 is such a record, and stays.
- The page *Architecture* will start with this list.
