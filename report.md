# CS F411 Rod Cutting Project Report

**Team Members:** Miko Lemecha, Artyom Kesler  
**Due Date:** November 30, 2026  
**Language & Environment:** C++17 (`g++ 16.2.0`) on Windows 11

---

## 1. Project Overview

The rod-cutting problem is a classical optimization problem: Given an integer rod length $n$ and a price table $p[1], p[2], \dots, p[n]$ where $p[i]$ is the selling price of a piece of length $i$, we want to divide $n$ into positive integer piece lengths $c_1, c_2, \dots, c_k$ such that:
$$\sum_{j=1}^{k} c_j = n \qquad \text{so the pieces add up to the length of the full rod, and} \qquad \sum_{j=1}^{k} p[c_j] \text{, which is the revenue summed from selling each individual piece, is maximized.}$$

This is for the purpose of finding the best way to cut the $n$-length rod into smaller pieces to maximize total revenue.

Note that there is no cost to cut the rod.

In `rod_cutting.cpp`, we compare three algorithmic approaches to this problem:

1. **Direct Recursive Algorithm: TODO**
2. **Bottom-Up Dynamic Programming (`rodCutBottomUpDP`):** Computes and stores the optimal revenue from smallest subproblem to largest, while recording the optimal first piece length `firstCut[j]` at each step to reconstruct a valid optimal cutting plan.
3. **Greedy Heuristic: TODO**

---

## 2. Direct Recursive Algorithm (Question 1)

*(TODO: Complete Question 1(a)–(d), note recurrence $R(0)=0, R(n)=\max_{1\le i\le n}\{p[i]+R(n-i)\}$ and running time $\Theta(2^n)$.*

---

## 3. Bottom-Up Dynamic Programming (Question 2)

### Algorithm Design
Our function `rodCutBottomUpDP(int rodLength, const std::vector<int>& prices)` allocates two arrays of size $n + 1$:
* `maxRevenue` ($R[0 \dots n]$), initialized with $R[0] = 0$;
* `firstCut` ($s[0 \dots n]$), storing the length of the first piece that achieves the maximum revenue for each subproblem length $j$.

For each rod length $j = 1, 2, \dots, n$, the algorithm evaluates:
$$R[j] = \max_{1 \le i \le j} \{p[i] + R[j - i]\}$$
*(Note: Because C++ `std::vector` is 0-indexed, so to look at $p[i]$, you have to subract 1 from `i`.*

Whenever a candidate `prices[i - 1] + maxRevenue[j - i]` is an improvement over the current `bestRevenue`, we update both `bestRevenue` and `bestFirstCut = i`. After filling both tables, the function builds the optimal list of piece lengths and returns a `RodCutResult` struct containing both `maxRevenue[n]` and `optimalCuts`.

### Why the Algorithm Is Bottom-Up (Question 2e)
The algorithm is **bottom-up** because it solves subproblems in increasing order of rod length: $j = 0, 1, 2, \dots, n$. In the recurrence for length $j$, every candidate first cut $i$ satisfies: $$0 \le j - i \le j - 1$$
Therefore, every leftover piece has length $j - i$, and since $i \ge 1$, that leftover piece is strictly smaller than $j$. By the time we reach length $j$, we have already solved and saved the best answers for all integers smaller than $j$, and so we do not have to recalculate what to do with the leftover piece recursively; the computer looks up the saved number in the array $R[j - i]$ at running time $O(1)$.

---

## 4. Greedy Heuristic (Question 3)

*(TODO: Complete Question 3(a)–(c); note that greedy is not always optimal.)*

---