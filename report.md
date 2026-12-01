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

### Explain why the algorithm is bottom-up and why previously computed entries are sufficient to compute R[j]. (Question 2e)
The algorithm is **bottom-up** because it solves subproblems in increasing order of rod length: $j = 0, 1, 2, \dots, n$. In the recurrence for length $j$, every candidate first cut $i$ satisfies: $$0 \le j - i \le j - 1$$
Therefore, every leftover piece has length $j - i$, and since $i \ge 1$, that leftover piece is strictly smaller than $j$. By the time we reach length $j$, we have already solved and saved the best answers for all integers smaller than $j$, and so we do not have to recalculate what to do with the leftover piece recursively; the computer looks up the saved number in the array $R[j - i]$ at running time $O(1)$.

---

## 4. Greedy Heuristic (Question 3)

*(TODO: Complete Question 3(a)–(c); note that greedy is not always optimal.)*

---

## 5. Correctness and Solution Reconstruction (Question 4)

### Explain why the DP recurrence considers every possible first piece length. (Question 4a)
Any valid cutting plan for a rod of length $j \ge 1$ must contain at least one piece of positive integer length. Let $i$ be the length of the first piece in that plan: since all piece lengths are positive integers summing to $j$, the first piece must satisfy $1 \le i \le j$ (where $i = j$ corresponds to selling the rod whole with no cuts). Once the first piece of length $i$ is fixed, the remaining rod has length $j - i$, and the maximum total revenue achievable with first piece the summed-up price of the $i$-length piece and the best possible price of the rest of the rod, or $p[i] + R[j - i]$. Because the inner loop iterates over every integer $i \in \{1, 2, \dots, j\}$, the recurrence evaluates every possible first piece length and cannot omit any cutting plan.

### Give a clear argument, using induction on rod length, that the bottom-up DP computes the optimal revenue for every length from 0 through n. (Question 4b)
**Claim:** After iteration $j$ of the outer loop completes, $R[j] = \text{OPT}(j)$, where $\text{OPT}(j)$ denotes the maximum possible revenue for a rod of length $j$, for all $0 \le j \le n$.

* **Base Case ($j = 0$):** A rod of length $0$ cannot be cut into any positive-length pieces, so its only valid revenue is $\text{OPT}(0) = 0$. The algorithm initializes `maxRevenue[0] = 0`, so $R[0] = \text{OPT}(0)$ holds.
* **Inductive Hypothesis:** $1 \le j \le n$, and assume that for every smaller integer $k$ ($0 \le k < j$), the algorithm has already computed $R[k] = \text{OPT}(k)$.
* **Inductive Step:** For length $j$, the algorithm computes:
  $$R[j] = \max_{1 \le i \le j} \{p[i] + R[j - i]\}$$
  We show $R[j] = \text{OPT}(j)$:
  1. **$R[j] \le \text{OPT}(j)$ (No Illegal Moves):** For every $i \in \{1, \dots, j\}$, we have $0 \le j - i < j$, so by the inductive hypothesis $R[j - i] = \text{OPT}(j - i)$. Thus $p[i] + R[j - i]$ equals the revenue of a valid cutting plan for 100% of the rod (a piece of length $i$ combined with an optimal plan for length $j - i$). Because $\text{OPT}(j)$ is the maximum revenue over all valid plans for length $j$, this plan cannot beat it, which means $p[i] + R[j - i] \le \text{OPT}(j)$, and hence $R[j] \le \text{OPT}(j)$.
  2. **$R[j] \ge \text{OPT}(j)$ (We Didn't Miss the Winning Move):** Let $C^*$ be an optimal cutting plan for length $j$, and let $i^*$ ($1 \le i^* \le j$) be the length of its first piece. The remaining pieces of $C^*$ form a valid cutting plan for length $j - i^*$, so their combined revenue is at most $\text{OPT}(j - i^*)$. Applying the inductive hypothesis to $j - i^* < j$ tells us that the best total payout equals the first piece's price plus the best payout for the rest of the pieces, which equals the first piece's price plus our algorithm's saved answer for the rest, which is less than or equal to our algorithm's final answer, which satisfies:
     $$\text{OPT}(j) \le p[i^*] + \text{OPT}(j - i^*) = p[i^*] + R[j - i^*] \le \max_{1 \le i \le j}\{p[i] + R[j - i]\} = R[j]$$
  Since the first part shows that the score is **at most** the best possible score, and the second part shows the score is **at least** the best possible score:

By strong induction, $R[j] = \text{OPT}(j)$ for all $0 \le j \le n$.

### Explain how your stored information is used to reconstruct an optimal cutting plan. (Question 4c)
During table computation, `firstCut[j]` records a piece length $i \in \{1, \dots, j\}$ such that $R[j] = p[i] + R[j - i]$. To reconstruct an optimal cutting plan for length $n$, we set `remaining = n` and repeatedly:
1. Look up `piece = firstCut[remaining]` and append `piece` to `optimalCuts`.
2. Update `remaining = remaining - piece`.
3. Stop when `remaining == 0`.

Since `piece >= 1` at every step, `remaining` strictly decreases and terminates in at most $n$ steps.

**Worked Example — Required Common Test Instance ($n = 5, p = [2, 5, 7, 8, 10]$):**

| Subproblem Length $j$ | 0 | 1 | 2 | 3 | 4 | 5 |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| **`maxRevenue[j]` ($R[j]$)** | 0 | 2 | 5 | 7 | 10 | 12 |
| **`firstCut[j]`** | 0 | 1 | 2 | 1 | 2 | 1 |

Tracing backward from `remaining = 5`:
1. `remaining = 5` $\rightarrow$ `firstCut[5] = 1` $\rightarrow$ append `1`, `remaining = 4`.
2. `remaining = 4` $\rightarrow$ `firstCut[4] = 2` $\rightarrow$ append `2`, `remaining = 2`.
3. `remaining = 2` $\rightarrow$ `firstCut[2] = 2` $\rightarrow$ append `2`, `remaining = 0` (stop).

Reconstructed optimal cutting plan: **`[1, 2, 2]`**.

### Verify that the reconstructed piece lengths sum to n and that their prices add up to the reported revenue. (Question 4d)
For the worked example above (`n = 5`, `cuts = [1, 2, 2]`, `maxRevenue = 12`):
* **Piece lengths sum to $n$:** $1 + 2 + 2 = 5 = n$.
* **Piece prices sum to reported revenue:** $p[1] + p[2] + p[2] = 2 + 5 + 5 = 12 = R[5]$.

In `rod_cutting.cpp`, the function `verifyCutPlan()` enforces both checks programmatically on every run, confirming `PASS` across all executions.

