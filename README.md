# Erdős #141: exact census of consecutive primes in arithmetic progression up to 10^13

Erdős Problem #141 asks whether, for every k ≥ 3, there are k consecutive primes in arithmetic
progression (a CPAP-k). Examples are known for 3 ≤ k ≤ 10; k ≥ 11, and infinitude for any fixed k, are open.

**Outcome: finite computational partial result.** This does not solve #141 and finds no CPAP-11. It extends
the exact, exhaustive census of equal-gap blocks of consecutive primes from 10^11 (davidbp87-droid,
github.com/davidbp87-droid/erdos-141-cpap-census-1e11, 24 Dec 2026; 10^9 in the July 2026 working report
erdosproblemaday.com/report/141) to 10^13, and lists every CPAP-6 below 10^13.

## Definitions (same as the 10^11 census)

A CPAP-k *window* is k consecutive primes forming an arithmetic progression (k − 1 equal adjacent gaps); it is
counted when its last term is ≤ X. A *maximal block* of length k is a maximal equal-gap run of k consecutive
primes; it is counted when its last term is ≤ X and the next gap is different (no block runs across 10^13 here,
so the truncation rule of the 10^11 census does not matter).

## Result

π(10^13) = 346,065,536,839.

| k | windows, last term ≤ 10^11 | ≤ 10^12 | ≤ 10^13 | maximal blocks ≤ 10^13 | first start |
|---|---:|---:|---:|---:|---:|
| 3 | 89,648,445 | 756,279,950 | 6,470,105,925 | 5,988,869,536 | 3 |
| 4 | 3,941,664 | 30,475,003 | 241,128,065 | 239,112,966 | 251 |
| 5 | 10,847 | 106,792 | 1,019,741 | 970,975 | 9,843,019 |
| 6 | 239 | 2,527 | 24,383 | 24,383 | 121,174,811 |
| ≥ 7 | 0 | 0 | 0 | 0 | — |

(Maximal blocks ≤ 10^12: 695,436,736 / 30,263,946 / 101,738 / 2,527 for k = 3, 4, 5, 6.)

- **No CPAP-7 has its last term ≤ 10^13**, so the longest block of consecutive primes in arithmetic progression
  below 10^13 has length 6. (Expected: OEIS A006560 notes a(7) is expected to exceed 10^21, and the smallest
  known CPAP-7 is about 7.1·10^22.)
- **All 24,383 CPAP-6 below 10^13** are listed in `cpap6_list.txt` (start, common difference). Their
  differences are 30 (24,315 blocks), 60 (67) and 90 (1). The first with difference 60 starts at
  293,826,343,073 and the only one with difference 90 at 8,560,443,932,347, both as stated in OEIS A058362.
  The last CPAP-6 below 10^13 starts at 9,999,175,504,733.

## Checks

- The 10^11 part reproduces the earlier census exactly: same window and block counts for every k, the same 239
  CPAP-6, and the same gap-sequence fingerprint (FNV-1a 64 over the two little-endian bytes of each prime gap
  from 2 to the largest prime ≤ 10^11): `b657956c9880d353` (`logs/f11.txt`).
- The first 102 CPAP-6 starts equal the OEIS A058362 b-file (all 102 entries), and the first occurrences with
  differences 60 and 90 equal the OEIS comments.
- The prime counts of the chunks add up to π(5·10^11) = 19,308,136,142 and π(10^13) = 346,065,536,839.
- The chunked run (20 chunks, `logs/c_*.txt`) was checked for chunk-boundary effects: each chunk is seeded with
  the 14 primes before its start, and chunk sums equal single runs (e.g. 0–10^9 vs two halves).
- An independent program, `own141.cpp` (own segmented sieve of Eratosthenes, no primesieve, separate run logic),
  gives identical output on 0–10^9 and on three windows of the 10^13 range: [5·10^12, 5.01·10^12],
  [9.99·10^12, 10^13] and [8.56·10^12, 8.565·10^12] (`spot/`).
- A third program written separately by a blind reviewer, `check_ring/rv.cpp` (own odd-only sieve, a ring
  buffer that compares gaps directly, no run state), reproduces 0–10^11 exactly (all counts and the same 239
  CPAP-6) and three more windows of length 5·10^9: [1.9975, 2.0025]·10^12, [8.4975, 8.5025]·10^12 and
  [6.123, 6.128]·10^12, including the CPAP-6 found there. 30 random CPAP-6 of the list were rechecked by
  Miller–Rabin (six primes, no prime in between, not extendable to seven).
- The reviewer found one boundary bug in the version that produced the logs (`logs/cpap_as_run.cpp`): the
  seed took primes ≤ lo + 1, so when lo + 1 is prime a run could be cut there. Among the 20 chunk starts this
  happens only at 8.5·10^12, where the gaps on both sides (22 and 2) differ, so no count changes; the reviewer
  confirmed it on [8.4975, 8.5025]·10^12. `cpap.cpp` is the fixed version and gives the same output there.

## Second session (independent recheck, 24 Dec 2026)

A separate Claude session, without the original run, rechecked the shipped files:

- `agg.py` over `logs/f11.txt` and the 20 `logs/c_*.txt` gives exactly the totals in the table, for 10^12 and for
  10^13, with contiguous chunk bounds. π(10^12) = 37,607,912,018 and π(10^13) = 346,065,536,839 agree with the
  known values, and the 3-term count to 10^12 (756,279,950) agrees with OEIS A055206.
- Its own numpy segmented sieve to 10^9 gives π = 50,847,534, 1,328,401 three-term windows (OEIS A055206 to 10^9)
  and the single CPAP-6 below 10^9, the same as `cpap6_list.txt`.
- `cpap6_list.txt` has 24,383 lines with differences 30 / 60 / 90 = 24,315 / 67 / 1. Miller–Rabin on 42 entries
  (40 random, the last one and the difference-90 one): six primes, no prime in between, and neither neighbouring
  gap equals the difference, so none extends to seven.
- The `spot/` outputs of `own141.cpp` (o1–o3) are identical to those of `cpap.cpp` (c1–c3).

Not rechecked here: the C++ programs were not rerun (no compiler on that machine), the FNV fingerprint was not
recomputed, and the outputs of `check_ring/rv.cpp` are described above but not included in this repository.

## Reproduce

```
# primesieve 12.6 from github.com/kimwalisch/primesieve (static lib)
g++ -O3 -I primesieve/include cpap.cpp primesieve/libprimesieve.a -lpthread -o cpap
./cpap 0 100000000000 fnv > f11.txt
cat logs/jobs.txt | xargs -P4 -L1 sh -c './cpap $0 $1 > c_$1.txt'   # 1e11..1e13 in 20 chunks
cd logs && python3 ../agg.py && cd ..                                # totals (reads f11.txt and c_*.txt)
g++ -O3 own141.cpp -o own141 && ./own141 5000000000000 5010000000000
```

The whole run takes about 15 minutes on 4 cores.

Tools: Claude Opus (Anthropic) wrote and ran the programs. No human check is claimed.
