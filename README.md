# Erdős Problem #945 — exact F(2·10^9)=14, first length-14 run, and a length-15 witness at 10^16

**Outcome class: finite partial result.** This does not solve Erdős
Problem #945, does not determine the growth of F(x), and is not
prize-eligible (no prize is known for #945).

## Problem

Let τ(m) be the number of positive divisors of m, and let F(x) be the
maximal k such that there exist n+1, …, n+k ≤ x with
τ(n+1), …, τ(n+k) pairwise distinct. Estimate F(x); in particular, is
F(x) ≤ (log x)^{O(1)}? (Erdős–Mirsky; erdosproblems.com/945, open as
checked 2026-12-24. Erdős–Mirsky proved
(log x)^{1/2}/log log x ≪ F(x) and log F(x) ≪ (log x)^{1/2}/log log x.)

December 2026 activity found in searches on 2026-12-24 consists of
almost-all / exceptional-set results (Zenodo 24702185, 24739790,
24702222; aiXiv:2612.00245, 2612.00264), which explicitly give no
improvement on F(x) itself, plus a Lean equivalence of the two
phrasings. No exact values of F(x), first-occurrence table, or explicit
long witness was found in those searches; the novelty claim below is
subject to that dated-search caveat.

## Results

1. **Exact census to 2·10^9.** F(10^9) = 13 and F(2·10^9) = 14.
   First occurrences (start of the first window of each length):
   length 10 at 95,499; 11 at 590,890; 12 at 16,023,339;
   13 at 16,475,964; **14 at 1,745,175,039**
   (τ values 12, 80, 16, 96, 8, 6, 32, 4, 24, 128, 2, 48, 20, 36).
   Full record table and endpoint counts are in `logs/census_2e9.log`.
   In particular there is no length-14 window ending at or before
   10^9, and no length-15 window ending at or before 2·10^9.

2. **Explicit length-15 witness.** The 15 consecutive integers
   starting at **10,000,000,018,426,211** have τ values
   2, 144, 8, 48, 64, 256, 16, 128, 4, 96, 20, 32, 12, 80, 24,
   pairwise distinct. Hence F(10,000,000,018,426,225) ≥ 15.
   It was found by scanning [10^16, 10^16+10^8) with the same
   segmented code (`logs/interval_1e16.log`); only the witness
   itself is claimed, not maximality in that interval. A further
   scan of [10^16+10^8, 10^16+4·10^8) found four more length-15
   windows and no length-16 window (`logs/interval_1e16_ext.log`);
   that non-result is reported for the record, not claimed as a bound.

## Method and verification

- `census.c`: segmented trial division by all primes ≤ √(hi)
  (remainder > 1 is prime), then a last-occurrence sliding window
  giving, at each x, the longest suffix ending at x with distinct
  τ values. Exact F claims use lo = 1 (windows crossing lo are not
  seen). Run under `nice -n 10`.
- `census_alt.c`: independent linear-sieve implementation;
  byte-identical output to `census.c` on [1, 2·10^7]
  (`logs/census_2e7.log` vs `logs/census_alt_2e7.log`), covering the
  first length-12 and length-13 records. (An earlier prime-power
  variant that missed prime factors > √(hi) was caught by this
  cross-check and discarded.)
- `verify.py`: independent Pollard-rho factorisation; checks every
  record window above, the length-15 witness with full
  factorisations, brute-force τ agreement for n < 2000, and negative
  controls (extending the length-13 and length-15 windows by one on
  either side is not all-distinct). Output: `logs/verify.log`.

## Reproduce

```sh
gcc -O3 -march=native -o census census.c -lm
gcc -O3 -march=native -o census_alt census_alt.c
nice -n 10 ./census 1 2000000000        # exact census (~minutes)
nice -n 10 ./census 10000000000000000 10000000099999999   # witness interval
nice -n 10 ./census_alt 1 20000000      # cross-check
python3 verify.py
```

## Disclosure

Prepared with AI assistance (Muse Spark 1.3) at the authorisation of
David Balsa <davidbp87@gmail.com>, who did not personally check the
mathematics. Not peer reviewed. Finite partial result only.


Correction (2026-12-24, review xxk996): OEIS A048892 already lists all these records and runs up to length 18, with length 15 first at 31,287,652,672. The computations are correct but not new; novelty is withdrawn.
