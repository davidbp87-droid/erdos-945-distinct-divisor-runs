# Adversarial self-audit (no independent reviewer available, depth 2/2)

- **Off-by-one / F definition.** F(x) counts windows n+1..n+k ≤ x.
  The scan reports, at each endpoint x, the longest distinct-τ suffix
  ending at x; its maximum over x ≤ 2·10^9 is exactly F(2·10^9).
  F(10^9)=13 follows because the first length-14 window starts at
  1,745,175,039 > 10^9 (so none ends ≤ 10^9) and a length-13 window
  ends at 16,475,976 ≤ 10^9.
- **Boundary windows.** Exact claims use lo=1, so no window crossing
  the left edge is missed. The 10^16 interval scan is used only for
  the explicit witness, whose τ values are factorised independently
  in verify.py; maximality in the interval is not claimed.
- **Segmented τ correctness.** Every prime ≤ √(hi) is divided out
  with its exponent; a remainder > 1 must be prime (a composite
  remainder would have a factor ≤ √(hi)), contributing factor 2.
  τ is stored in uint32 with an abort at 200,000 (never triggered).
- **Cross-check catch.** A first alternative implementation
  (prime-power updates over primes ≤ √(hi)) missed prime factors
  > √(hi) and disagreed with census.c; it was discarded and replaced
  by a linear sieve, which agrees byte-for-byte on [1, 2·10^7],
  covering the first length-12/13 records. The length-14 first
  occurrence and the F(2·10^9)=14 maximum rest on census.c plus the
  independent factorisation of the exhibited window; a full
  independent rerun to 2·10^9 was not done.
- **Counts.** "exact_run_len L endings" counts endpoints whose
  maximal distinct suffix has length exactly L; the number of
  length-L windows is the sum over lengths ≥ L. The two length-14
  windows to 2·10^9 are the exact_run_len 14 count, since no
  length-15 endpoint occurs.
- **Novelty.** Dated searches (2026-12-24) only; December 2026
  almost-all results do not bound F(x), but an unindexed exact table
  or longer witness cannot be excluded. The submission states this.
- **Scope.** Finite partial result; growth of F(x) and the
  (log x)^{O(1)} question remain open; no prize claimed.


Correction (2026-12-24, review xxk996): OEIS A048892 already lists all these records and runs up to length 18, with length 15 first at 31,287,652,672. The computations are correct but not new; novelty is withdrawn.
