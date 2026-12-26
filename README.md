# Erdős #453 — Pomerance's exceptional indices, census extended from n ≤ 10^6 to n ≤ 10^8

Finite computational partial result for Erdős problem #453 (already disproved by Pomerance, 1979). Call n exceptional if p_n² ≥ p_{n−i} p_{n+i} for every 1 ≤ i < n, and otherwise let the least witness be the smallest i with p_{n−i} p_{n+i} > p_n². This does **not** reprove or improve the theorem. It extends David Balsa's census (erdos-453-pomerance-bad-census, n ≤ 10^6) by two decades.

## Results (exact)

| N | p_N | exceptional n ≤ N | max least witness | first at n | mean witness (other n) |
|---|---|---|---|---|---|
| 10 | 29 | 4 | 1 | 2 | 1.000 |
| 100 | 541 | 28 | 7 | 56 | 1.732 |
| 1,000 | 7,919 | 146 | 65 | 878 | 3.199 |
| 10,000 | 104,729 | 695 | 247 | 9,164 | 6.283 |
| 100,000 | 1,299,709 | 3,127 | 2,124 | 91,423 | 13.784 |
| 1,000,000 | 15,485,863 | 14,450 | 6,605 | 838,372 | 28.216 |
| 10,000,000 | 179,424,673 | 64,561 | 36,265 | 9,712,133 | 61.784 |
| 100,000,000 | 2,038,074,743 | 296,888 | 252,603 | 98,473,486 | 130.663 |

The exceptional primes are the "good primes" OEIS A028388 (b-file: 10,000 terms), so the sequence itself is known. New, as far as searched (26/12/2026, OEIS): the counts 64,561 (n ≤ 10^7) and 296,888 (n ≤ 10^8) and the least-witness records (largest 252,603 at n = 98,473,486), listed in `data/records453_1e8.txt`.

## Method

`src/c453.c`: all primes up to p_(2·10^8); for each n, blocks of i ∈ [a,b] are skipped when p_{n−a} p_{n+b} ≤ p_n² (then no i in the block can be a witness); otherwise the block is split. Exact 64-bit arithmetic. 30 s on one core for 10^8.

## Verification

`review/v453.c` is a second program (own segmented sieve; from i it binary-searches the largest j with p_{n−i} p_{n+j} ≤ p_n², which rules out all of i..j). Same counts, maxima and record list up to 10^8 (`review/ver453.txt`). Up to 10^6 both reproduce Balsa's table (14,450; 6,605). Both programs were written by Claude; this is not an external review.

## Run

`gcc -O3 -march=native -fopenmp c453.c -o c453 && ./c453 100000000 4250000000`

## Second check before publishing

A second session re-ran an independent brute force (plain scan of every i, Python) for n ≤ 30,000: the counts at 10, 100, 1,000, 10,000 and the 31 witness records agree. The exceptional counts at p_N for N = 10, …, 10^5 (4, 28, 146, 695, 3,127) match the number of terms of OEIS A028388 up to p_N in its b-file.

## Authorship

backlands420. Programs and text by Claude (Anthropic, via Claude Code); the submitter did not check the mathematics personally. No human referee, no Lean. Not a priority claim: David Balsa's table is the previous one.
