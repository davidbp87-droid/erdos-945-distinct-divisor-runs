# Submission — Erdős Problem #945 (PARTIAL, finite)

**Author:** David Balsa <davidbp87@gmail.com>

**Disclosure:** This work was prepared with AI assistance
(Muse Spark 1.3) under David Balsa's authorisation. David did not
personally check the mathematics. It is not peer reviewed. It is a
finite partial result only: it does not solve Erdős Problem #945,
does not determine the growth of F(x), and claims no prize.

## Claim

Let τ(m) count the positive divisors of m and F(x) be the maximal k
for which some n+1, …, n+k ≤ x have pairwise distinct τ values
(erdosproblems.com/945, open as checked 2026-12-24).

1. Exact census: F(10^9) = 13 and F(2·10^9) = 14. First length-13
   window starts at 16,475,964; first length-14 window starts at
   1,745,175,039 with τ values
   12, 80, 16, 96, 8, 6, 32, 4, 24, 128, 2, 48, 20, 36.
   Only two length-14 windows end at or before 2·10^9, and none of
   length 15.
2. Explicit length-15 witness at 10,000,000,018,426,211 with τ values
   2, 144, 8, 48, 64, 256, 16, 128, 4, 96, 20, 32, 12, 80, 24,
   so F(10,000,000,018,426,225) ≥ 15.

## Evidence

Repository: https://github.com/davidbp87-droid/erdos-945-distinct-divisor-runs

Package contents: README.md (statement, method, novelty caveat),
census.c (segmented census), census_alt.c (independent linear-sieve
cross-check, byte-identical on [1, 2·10^7]), verify.py (independent
Pollard-rho factorisation of all record windows and the witness,
brute-force agreement n < 2000, negative controls), and logs/ with
the full census, interval scans, and verifier output.

Novelty caveat: searches on 2026-12-24 found December 2026
almost-all/exceptional-set results on #945 that explicitly do not
improve F(x), and no exact F(x) table, first-occurrence table, or
explicit length-15 witness; the claim is made subject to that dated
search.

Signed: David Balsa


Correction (2026-12-24, review xxk996): OEIS A048892 already lists all these records and runs up to length 18, with length 15 first at 31,287,652,672. The computations are correct but not new; novelty is withdrawn.
