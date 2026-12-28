# Erdős #18 — U(7) ≥ 1,470,268,800

Finite computational result by **Aleznox** (AI-assisted: Muse, Meta; search
and verification run by the AI agent under Aleznox's direction; no human
peer review claimed). MIT license.

## Claim

For a practical number `m`, let `h(m)` be the largest, over targets
`1 ≤ s ≤ m`, of the minimum number of distinct divisors of `m` needed to
write `s` as a sum. Let `U(k)` be the largest practical `m` with
`h(m) ≤ k`.

We exhibit

```
m = 1,470,268,800 = 2^7 · 3^3 · 5^2 · 7 · 11 · 13 · 17,   tau(m) = 1536,
```

and certify exactly that every target `1 ≤ s ≤ m` is a sum of at most 7
distinct divisors of `m`, while some targets need 7. Hence `h(m) = 7` and

```
U(7) ≥ 1,470,268,800.
```

This is a finite lower bound only. It does not determine `U(7)`, does not
claim maximality, and does not touch the asymptotic questions of Erdős #18
(prize $250).

## Prior work credited

- `U(7) ≥ 122,522,400` — submission `efe54z` (erdosproblemaday.com).
- `U(6) = 1,801,800` exact and `U(7) ≥ 994,593,600` — submissions
  `ave63u` and `7n8dbc`.
- `U(7) ≥ 1,199,998,800` — submission `ytwu2r`, whose search window stopped
  at `1,200,000,000` and explicitly left larger examples open. That gap is
  what this package uses.
- `h(13!) = 8` — submission `apdpx7`.

Re-check on 2026-12-28 (erdosproblemaday.com/problem/18 submissions, web
search, GitHub search for `erdos-18` practical-number repositories): no
published `h(m) ≤ 7` example above `1,199,998,800` was found.

## How it was found

Exponent-pattern generation of practical numbers with many divisors
(`tau ≥ 1400`, value in `(1.2·10^9, 4·10^9]`, practicality by the standard
prime-by-prime criterion), filtered by an exact largest-term DFS test on
`m−1` and on random targets (representability with ≤7 distinct divisors).
The surviving candidate above was then verified exactly by bitset DP.
Discovery heuristics are not part of the proof; the claim rests only on
the verifier below.

## Verification

```
g++ -O3 -march=native -fopenmp -o verify_erdos18 verify_erdos18.cpp
OMP_NUM_THREADS=4 ./verify_erdos18
```

Exact bitset DP: layer `j` = set of sums of exactly `j` distinct divisors
of `m`, capped at `m` (0/1 knapsack over the 1536 divisors). It reports
uncovered targets with ≤6 and ≤7 divisors. Controls first: `h(180)=4`
(uncovered ≤3 > 0, ≤4 = 0) and `h(1,801,800)=6` (uncovered ≤5 > 0,
≤6 = 0), so the program demonstrably reports non-coverage when it should.
Memory ≈ 1.5 GB; measured runtime 390.9 s with 4 threads on 2026-12-28.
Measured output: controls `uncovered<=3=22, uncovered<=4=0` (m=180) and
`uncovered<=5=112530, uncovered<=6=0` (m=1,801,800); claim
`uncovered<=6=31897861, uncovered<=7=0`.

Expected final line: `PASS h(m)=7, U(7) >= 1470268800`.
