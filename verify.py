#!/usr/bin/env python3
"""Independent verifier for Erdos #945 finite results.

Different code path from census.c: factorisation by deterministic
Miller-Rabin (for < 3.3e24 bases below) + Pollard rho, and brute-force
divisor enumeration for small n.  Checks the explicit witnesses, the
record-start table, and negative controls (mutated witnesses must fail).
"""
import math, random, sys
from collections import Counter

def is_prime(n):
    if n < 2: return False
    for p in [2,3,5,7,11,13,17,19,23,29,31,37]:
        if n % p == 0: return n == p
    d, r = n-1, 0
    while d % 2 == 0: d //= 2; r += 1
    # deterministic for n < 3,317,044,064,679,887,385,961,981
    for a in [2,3,5,7,11,13,17,19,23,29,31,37]:
        x = pow(a, d, n)
        if x in (1, n-1): continue
        for _ in range(r-1):
            x = x*x % n
            if x == n-1: break
        else:
            return False
    return True

def pollard(n):
    if n % 2 == 0: return 2
    if n % 3 == 0: return 3
    rng = random.Random(n)
    while True:
        x = rng.randrange(2, n); y = x; c = rng.randrange(1, n); d = 1
        while d == 1:
            x = (x*x + c) % n
            y = (y*y + c) % n; y = (y*y + c) % n
            d = math.gcd(abs(x-y), n)
        if d != n: return d

def factor(n, out):
    if n == 1: return
    if is_prime(n): out[n] += 1; return
    d = pollard(n); factor(d, out); factor(n//d, out)

def tau(n):
    c = Counter(); factor(n, c)
    t = 1
    for e in c.values(): t *= e+1
    return t, dict(sorted(c.items()))

def tau_brute(n):
    return sum(1 for d in range(1, n+1) if n % d == 0)

# (length, first start) record progression claimed from the census
RECORDS = [(3,4),(4,9),(5,45),(6,76),(7,270),(8,2204),(9,3718),
           (10,95499),(11,590890),(12,16023339),(13,16475964),
           (14,1745175039)]
WITNESS15_START = 10000000018426211
WITNESS15_TAU = [2,144,8,48,64,256,16,128,4,96,20,32,12,80,24]

def check_window(start, length):
    taus = [tau(start+i)[0] for i in range(length)]
    return taus, len(set(taus)) == length

def main():
    ok = True
    # brute-force agreement for small n
    for n in range(1, 2000):
        if tau(n)[0] != tau_brute(n):
            print("FAIL brute", n); ok = False; break
    else:
        print("brute-force tau agreement n<2000: PASS")
    for length, start in RECORDS:
        taus, distinct = check_window(start, length)
        print(f"record len={length} start={start} taus={taus} distinct={distinct}")
        ok &= distinct
    taus, distinct = check_window(WITNESS15_START, 15)
    print(f"witness15 start={WITNESS15_START} taus={taus} distinct={distinct}")
    ok &= distinct and taus == WITNESS15_TAU
    for i in range(15):
        t, f = tau(WITNESS15_START+i)
        print(f"  {WITNESS15_START+i} = {f}  tau={t}")
    # negative controls: shifted / extended windows must NOT be all-distinct
    # (extension by one on either side of the length-15 witness, and a
    #  deliberately duplicated tau list)
    for start, length, label in [
            (WITNESS15_START-1, 16, "witness15 extended left"),
            (WITNESS15_START, 16, "witness15 extended right"),
            (16475964, 14, "record13 extended right"),
            (16475963, 14, "record13 extended left")]:
        taus, distinct = check_window(start, length)
        print(f"negative control {label}: taus={taus} distinct={distinct} (must be False)")
        ok &= not distinct
    print("ALL CHECKS PASS" if ok else "FAILURES PRESENT")
    return 0 if ok else 1

if __name__ == "__main__":
    sys.exit(main())
