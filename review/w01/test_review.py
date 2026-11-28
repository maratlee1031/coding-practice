# Tests for review.py. Do not change this file.
#   python test_review.py
import random
import threading
import time

import review


def brute_closest_repeat(nums):
    best = -1
    for i in range(len(nums)):
        for j in range(i + 1, len(nums)):
            if nums[i] == nums[j] and (best == -1 or j - i < best):
                best = j - i
    return best


def brute_best_split(nums):
    diffs = [abs(sum(nums[:i]) - sum(nums[i:])) for i in range(1, len(nums))]
    return 1 + diffs.index(min(diffs))


def brute_count_pairs(nums, lo, hi):
    n = len(nums)
    return sum(1 for i in range(n) for j in range(i + 1, n) if lo <= nums[i] + nums[j] <= hi)


def brute_clean(readings):
    out = []
    for x in readings:
        if x != -1 and (not out or out[-1] != x):
            out.append(x)
    return out


def call_clean(r):
    k = review.clean_readings(r)
    return k, r


def run(name, cases, fast_case):
    """cases: list of (call, expected). fast_case: (call, expected) on big input."""
    try:
        for call, expected in cases:
            got = call()
            if got != expected:
                print(f"[FAIL] {name}: expected {expected!r}, got {got!r}")
                return
    except Exception as e:
        print(f"[FAIL] {name}: {type(e).__name__}: {e}")
        return
    print(f"[PASS] {name}")
    call, expected = fast_case
    result = {}

    def worker():
        try:
            result["got"] = call()
        except Exception as e:
            result["error"] = e

    # Run the big input in a background thread so a slow answer cannot hang the tests.
    start = time.perf_counter()
    t = threading.Thread(target=worker, daemon=True)
    t.start()
    t.join(timeout=3)
    ms = (time.perf_counter() - start) * 1000
    if t.is_alive():
        print(f"[SLOW] {name} speed: still running after 3 s, try a faster idea")
        return
    if "error" in result:
        e = result["error"]
        print(f"[FAIL] {name} speed: {type(e).__name__}: {e}")
        return
    got = result["got"]
    if got != expected:
        print(f"[FAIL] {name} speed: wrong answer on the big input")
    elif ms > 1500:
        print(f"[SLOW] {name} speed: {ms:.0f} ms (limit 1500 ms), try a faster idea")
    else:
        print(f"[PASS] {name} speed: {ms:.0f} ms")


def main():
    rng = random.Random(7)

    # 1. closest_repeat
    cases = [(lambda: review.closest_repeat([7, 1, 3, 7, 1, 1]), 1),
             (lambda: review.closest_repeat([5, 2, 9, 2, 5]), 2),
             (lambda: review.closest_repeat([1, 2, 3]), -1),
             (lambda: review.closest_repeat([4]), -1)]
    for _ in range(300):
        a = [rng.randint(0, 9) for _ in range(rng.randint(1, 12))]
        cases.append((lambda a=a: review.closest_repeat(a[:]), brute_closest_repeat(a)))
    big = list(range(200000))
    big[150000] = 3
    big[199999] = 150001
    run("1 closest_repeat", cases, (lambda: review.closest_repeat(big[:]), 49998))

    # 2. best_split
    cases = [(lambda: review.best_split([3, 1, 2, 4, 3]), 3),
             (lambda: review.best_split([1, -1]), 1),
             (lambda: review.best_split([2, 2, 2, 2]), 2)]
    for _ in range(300):
        a = [rng.randint(-5, 9) for _ in range(rng.randint(2, 12))]
        cases.append((lambda a=a: review.best_split(a[:]), brute_best_split(a)))
    big = [1] * 200000
    big[0] = 1000
    run("2 best_split", cases, (lambda: review.best_split(big[:]), 99500))

    # 3. count_pairs_in_range
    cases = [(lambda: review.count_pairs_in_range([1, 4, 2, 7, 5], 6, 9), 6),
             (lambda: review.count_pairs_in_range([3, 3, 3], 6, 6), 3),
             (lambda: review.count_pairs_in_range([1], 0, 10), 0)]
    for _ in range(300):
        a = [rng.randint(-6, 6) for _ in range(rng.randint(1, 12))]
        lo = rng.randint(-8, 8)
        hi = lo + rng.randint(0, 6)
        cases.append((lambda a=a, lo=lo, hi=hi: review.count_pairs_in_range(a[:], lo, hi),
                      brute_count_pairs(a, lo, hi)))
    big = list(range(200000))
    # pairs i < j with 100000 <= i + j <= 100001 among 0..199999: 50000 + 50001
    run("3 count_pairs_in_range", cases,
        (lambda: review.count_pairs_in_range(big[:], 100000, 100001), 100001))

    # 4. clean_readings
    cases = [(lambda: call_clean([3, 3, -1, 3, 5, 5, -1, 2])[0], 3),
             (lambda: (lambda k, r: r[:k])(*call_clean([3, 3, -1, 3, 5, 5, -1, 2])), [3, 5, 2]),
             (lambda: call_clean([-1, -1])[0], 0),
             (lambda: (lambda k, r: r[:k])(*call_clean([4, -1, 4, 7])), [4, 7])]
    for _ in range(300):
        a = [rng.choice([-1, 1, 1, 2, 3]) for _ in range(rng.randint(0, 12))]
        cases.append((lambda a=a: (lambda k, r: r[:k])(*call_clean(a[:])), brute_clean(a)))
    big = [i // 3 if i % 5 else -1 for i in range(200000)]
    expected_k = len(brute_clean(big))
    run("4 clean_readings", cases, (lambda: call_clean(big[:])[0], expected_k))


if __name__ == "__main__":
    main()
