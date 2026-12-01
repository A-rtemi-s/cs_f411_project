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

1. **Direct Recursive Algorithm (`rodVal`):** Directly evaluates the recursive definition by trying every possible first cut and recursively solving the remaining length without storing past results.
2. **Bottom-Up Dynamic Programming (`rodCutBottomUpDP`):** Computes and stores the optimal revenue from smallest subproblem to largest, while recording the optimal first piece length `firstCut[j]` at each step to create a valid optimal cutting plan.
3. **Greedy Heuristic (`greedyRod`):** Repeatedly selects the fitting piece length with the highest price-per-unit ratio $p[i] / i$ and recurses on the remaining rod length.

---

## 2. Direct Recursive Algorithm (Question 1)

* **a)** See `rod_cutting.cpp` (`rodVal`).
* **b)** $R(0) = 0$ is the base case. A rod of length $0$ is worth $0$. $R(n)$ is the maximum value rod cutting of rod length $n$. $p[i]$ is the value of rod length $i$. $R(n - i)$ is the maximum value rod cutting of length $n - i$. $\max\{p[i] + R(n - i)\}$ is the greatest value of $p[i] + R(n - i)$ for all $1 \le i \le n$.
* **c)** The running time of this algorithm is $\Theta(2^n)$. Since the program does not store $R(i)$ for any $i$, it must make $2^n - 1$ recursive calls ($2^n$ total calls including the initial call) to find $R(n)$. For example, calculating $R(5)$ requires calculating $R(4)$ once, $R(3)$ twice, $R(2)$ four times, and $R(1)$ eight times.
* **d)**

| Rod Size | Prices | Output | Expected |
| :---: | :--- | :---: | :---: |
| 5 | `{2, 5, 7, 8, 10}` | 12 | 12 |
| 4 | `{1, 3, 5, 10}` | 10 | 10 |
| 6 | `{2, 6, 7, 8, 10, 12}` | 18 | 18 |
| 4 | `{1, 5, 8, 9}` | 10 | 10 |
| 1 | `{1}` | 1 | 1 |
| 5 | `{1, 2, 3, 2, 1}` | 5 | 5 |
| 4 | `{1, 1, 1, 1}` | 4 | 4 |
| 10 | `{0, 1, 0, 0, 0, 0, 0, 0, 0, 2}` | 5 | 5 |

---

## 3. Bottom-Up Dynamic Programming (Question 2)

### Explain why the algorithm is bottom-up and why previously computed entries are sufficient to compute R[j]. (Question 2e)
The algorithm is **bottom-up** because it solves subproblems in increasing order of rod length: $j = 0, 1, 2, \dots, n$. In the recurrence for length $j$, every candidate first cut $i$ satisfies: $$0 \le j - i \le j - 1$$
Therefore, every leftover piece has length $j - i$, and since $i \ge 1$, that leftover piece is strictly smaller than $j$. By the time we reach length $j$, we have already solved and saved the best answers for all integers smaller than $j$, and so we do not have to recalculate what to do with the leftover piece recursively; the computer looks up the saved number in the array $R[j - i]$ at running time $O(1)$.

---

## 4. Greedy Heuristic (Question 3)

* **a)** At each step, the program will always cut a piece off the rod that corresponds to the greatest price-to-size ratio ($\frac{p[i]}{i}$). It will continue to do this with the remainder of the rod until there is no remainder.
* **b)**

| Rod Size | Prices | Greedy Output (Rev) | Greedy Cutting Plan | Expected Optimal |
| :---: | :--- | :---: | :--- | :---: |
| 5 | `{2, 5, 7, 8, 10}` | 12 | `[2, 2, 1]` | 12 |
| 4 | `{1, 3, 5, 10}` | 10 | `[4]` | 10 |
| 6 | `{2, 6, 7, 8, 10, 12}` | 18 | `[2, 2, 2]` | 18 |
| 4 | `{1, 5, 8, 9}` | 9 | `[3, 1]` | 10 |
| 1 | `{1}` | 1 | `[1]` | 1 |

* **c)** The greedy solution cannot always be optimal since it is not always correct. Consider the case in row 4 of the table above. Given pricings $P(1) = 1$, $P(2) = 5$, $P(3) = 8$, and $P(4) = 9$, the optimal solution cuts the rod into two pieces of length $2$, yielding a score of $10$. However, the greedy algorithm cuts the rod into lengths $3$ and $1$, since the greatest price-to-length ratio is $8/3$ at $P(3)$, yielding a total score of $9$. Since $9 < 10$, the algorithm fails.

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

---

## 6. Testing and Experimental Comparison (Question 5)

### Required Test Cases
We ran all three algorithms on the same price tables across the required common instance, a no-cut case, a multi-piece case, the greedy counterexample ($n = 4$), edge cases ($n = 1$ and $n = 0$), and three additional test cases. For every case, `verifyCutPlan()` confirmed that the DP cutting plan sums to $n$ and its prices sum to the reported optimal revenue:

| Test Case | $n$ | Prices $p[1 \dots n]$ | Recursive Rev | DP Rev & Cuts | DP Verified | Greedy Rev |
| :--- | :---: | :--- | :---: | :--- | :---: | :---: |
| Common Instance | 5 | `[2, 5, 7, 8, 10]` | `12` | `12`, `[1, 2, 2]` | PASS | `12` (matches optimal) |
| No-Cut Optimal | 4 | `[1, 3, 5, 10]` | `10` | `10`, `[4]` | PASS | `10` (matches optimal) |
| Multi-Piece Optimal | 6 | `[2, 6, 7, 8, 10, 12]` | `18` | `18`, `[2, 2, 2]` | PASS | `18` (matches optimal) |
| Greedy Counterexample | 4 | `[1, 5, 8, 9]` | `10` | `10`, `[2, 2]` | PASS | `9` (**SUBOPTIMAL**) |
| Edge Case ($p=[7]$) | 1 | `[7]` | `7` | `7`, `[1]` | PASS | `7` (matches optimal) |
| Edge Case ($p=[1]$) | 1 | `[1]` | `1` | `1`, `[1]` | PASS | `1` (matches optimal) |
| Base Case Edge Test | 0 | `[]` | `0` | `0`, `[]` | PASS | `0` (matches optimal) |
| Additional Case 1 | 5 | `[1, 2, 3, 2, 1]` | `5` | `5`, `[1, 1, 1, 1, 1]` | PASS | `5` (matches optimal) |
| Additional Case 2 | 4 | `[1, 1, 1, 1]` | `4` | `4`, `[1, 1, 1, 1]` | PASS | `4` (matches optimal) |
| Additional Case 3 | 10 | `[0, 1, 0, 0, 0, 0, 0, 0, 0, 2]` | `5` | `5`, `[2, 2, 2, 2, 2]` | PASS | `5` (matches optimal) |

### Timing and Scalability Benchmark
To see how the running times actually scale in practice, we timed all three algorithms on the same Windows 11 machine using `std::chrono::steady_clock`. We used a price table that starts with the common instance `{2, 5, 7, 8, 10}` and extends it with $p[i] = 2i$ for $i > 5$. For the direct recursive algorithm, we stopped at $n = 25$ (`MAX_RECURSIVE_N`) since larger sizes take far too long to finish; for DP and greedy, we also tested $n = 100, 500, 1000$:

| Rod Length ($n$) | Rec Rev | DP Rev | Greedy Rev | Rec Time ($\mu$s) | DP Time ($\mu$s) | Greedy Time ($\mu$s) | Verified |
| :---: | :---: | :---: | :---: | :---: | :---: | :---: | :---: |
| 5 | 12 | 12 | 12 | 0.11 | 0.46 | 0.03 | PASS |
| 10 | 25 | 25 | 25 | 3.68 | 0.77 | 0.13 | PASS |
| 15 | 37 | 37 | 37 | 118.59 | 1.14 | 0.29 | PASS |
| 20 | 50 | 50 | 50 | 3,663.74 | 1.46 | 0.45 | PASS |
| 25 | 62 | 62 | 62 | 109,267.90 | 2.04 | 0.67 | PASS |
| 100 | N/A | 250 | 250 | N/A | 20.16 | 10.94 | PASS |
| 500 | N/A | 1250 | 1250 | N/A | 445.25 | 301.37 | PASS |
| 1000 | N/A | 2500 | 2500 | N/A | 1,754.27 | 1,164.18 | PASS |

### Experimental Observations (Question 5e)
* **Running-Time Growth:** The difference between exponential and polynomial growth shows up very quickly. Every time $n$ increases by $5$, the direct recursive runtime jumps by roughly $2^5 = 32\times$—going from $0.11\ \mu\text{s}$ at $n = 5$ to $109,267.90\ \mu\text{s}$ ($\approx 109.3\ \text{ms}$) at $n = 25$. By contrast, bottom-up DP grows smoothly like $n^2$: when $n$ doubles from $500$ to $1000$, the runtime increases by roughly $4\times$ (from $445.25\ \mu\text{s}$ to $1,754.27\ \mu\text{s}$), finishing $n = 1000$ in about $1.75\ \text{ms}$. Greedy runs even faster in practice ($1,164.18\ \mu\text{s}$ at $n = 1000$) because it does not allocate DP tables or reconstruct cut lists, though its per-step scan still scales quadratically in the worst case.
* **Does Greedy Always Match Optimal?** No. Even though greedy happened to match the optimal revenue on the common $n = 5$ instance and our extended benchmark table (because length 2 had the best price-per-unit ratio of $2.5$ across the board), it fails on the $n = 4$ counterexample `p = [1, 5, 8, 9]`. There, greedy grabs the piece of length 3 first because $8/3 \approx 2.67$ is the highest ratio, which leaves a length-1 piece worth $1$ for a total of $9$, whereas cutting two pieces of length 2 earns $5 + 5 = 10$.

---

## 7. Complexity Analysis (Question 6)

Excluding the input `prices` array, the worst-case running time and auxiliary space usage for all three implementations are:

| Algorithm | Worst-Case Time | Auxiliary Space (excl. `prices`) |
| :--- | :---: | :---: |
| **Direct Recursive (`rodVal`)** | $\Theta(2^n)$ | $\Theta(n)$ |
| **Bottom-Up DP (`rodCutBottomUpDP`)** | $\Theta(n^2)$ | $\Theta(n)$ |
| **Greedy Heuristic (`greedyRod`)** | $O(n^2)$ | $O(n)$ |

### Direct Recursive Algorithm (`rodVal`)
* **Worst-Case Running Time — $\Theta(2^n)$:** Every time we call `rodVal(size, prices)`, it evaluates `size - 1` and loops over `i = size` down to `2`, making a recursive call for every smaller length `size - 1, size - 2, ..., 0`. If $T(n)$ is the total number of calls for length $n$, then $T(0) = 1$ and $T(n) = 1 + \sum_{k=0}^{n-1} T(k) = 2^n$. Because nothing is saved between calls, the exact same subproblems get recalculated over and over, leading to $\Theta(2^n)$ time.
* **Auxiliary Space — $\Theta(n)$:** There are no extra arrays allocated inside `rodVal`, so the only extra memory is the recursion call stack. In the worst case (repeatedly cutting off a piece of length $1$), the call stack goes $n$ frames deep before hitting the base case `size <= 0`, which uses $\Theta(n)$ space.

### Bottom-Up Dynamic Programming (`rodCutBottomUpDP`)
* **Worst-Case Running Time — $\Theta(n^2)$:** Unlike direct recursion, bottom-up DP solves each subproblem $j = 1, \dots, n$ exactly once and saves the result. For each length $j$, the inner loop checks $i = 1, \dots, j$, doing $O(1)$ work per step. Adding up all inner-loop iterations gives:
  $$\sum_{j=1}^{n} j = \frac{n(n + 1)}{2} = \Theta(n^2)$$
  Reconstructing the cuts in the `while` loop appends at most $n$ pieces, which takes $O(n)$ time. Overall, $\Theta(n^2) + O(n) = \Theta(n^2)$.
* **Auxiliary Space — $\Theta(n)$:** Excluding the input `prices` vector (passed by `const` reference), the function creates `maxRevenue` of size $n + 1$, `firstCut` of size $n + 1$, and `optimalCuts` of size at most $n$. That adds up to $2(n + 1) + n = \Theta(n)$ auxiliary space.

### Greedy Heuristic (`greedyRod`)
* **Worst-Case Running Time — $O(n^2)$:** Our recursive greedy implementation (`greedyRod`) does not pre-sort the pieces or use a heap/priority queue; instead, on each call with remaining length `size`, its `for` loop scans all fitting piece lengths $i = 2, \dots, \text{size}$ to find `maxRatio` maximizing $\frac{p[i]}{i}$, which takes $O(\text{size})$ time. In the worst case (when length $1$ always has the best ratio so `maxRatio = 1` every time), it makes $n$ recursive calls with `size` $= n, n - 1, \dots, 1$, giving $\sum_{k=1}^{n} k = \frac{n(n+1)}{2} = O(n^2)$ time. *(Note: If we instead pre-sorted the pieces by $p[i]/i$ once in $O(n \log n)$ time, the greedy selection could run in $O(n \log n)$ overall, at the cost of storing a sorted index array.)*
* **Auxiliary Space — $O(n)$:** `greedyRod` allocates no extra heap arrays; its auxiliary space comes from the recursion call stack. In the worst case (`maxRatio = 1` at every step), the recursion reaches depth $n$ before hitting `size <= 0`, using $O(n)$ call-stack space.

---

## 8. Conclusion

Comparing the three approaches makes the trade-offs between correctness and speed clear. The **direct recursive** algorithm (`rodVal`) is guaranteed to find the optimal revenue, but because it re-solves the same subproblems repeatedly, its $\Theta(2^n)$ runtime becomes unusable even around $n = 25$ ($109.27\ \text{ms}$ vs. $2.04\ \mu\text{s}$ for DP). The **greedy heuristic** (`greedyRod`) is simple and fast in practice, but as the $n = 4$ counterexample proves, picking the highest price-per-unit ratio at each step does not guarantee an optimal total revenue ($9$ instead of $10$). **Bottom-up dynamic programming** (`rodCutBottomUpDP`) is the clear winner: by saving each subproblem's answer in a table, it cuts the running time down from exponential $\Theta(2^n)$ to polynomial $\Theta(n^2)$ using only $\Theta(n)$ auxiliary space, while also letting us reconstruct and verify an exact optimal cutting plan in $O(n)$ time.

---

## 9. Contribution Statement

* **Miko Lemecha:** Implemented the direct recursive algorithm (`rodVal`) and greedy heuristic (`greedyRod`), answers and results in questions 1 and 3, wrote the induction correctness proof, complexity analysis in Question 6, and `README.md`.
* **Artyom Kesler:** Implemented bottom-up dynamic programming (`rodCutBottomUpDP`), formatted report.md, wrote the induction correctness proof, complexity analysis in Question 6, and `README.md`.