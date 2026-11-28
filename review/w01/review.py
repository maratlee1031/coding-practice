# Week 1 review - 4 new problems on this week's patterns.
# Write each function, then run the tests in this folder:
#   python test_review.py
# Each problem has a normal test and a speed test with 200,000 numbers.
# A slow O(n^2) answer passes the normal test but fails the speed test.


def closest_repeat(nums: list[int]) -> int:
    """Return the smallest distance j - i (i < j) with nums[i] == nums[j].
    Return -1 when no value appears twice.

    closest_repeat([7, 1, 3, 7, 1, 1]) -> 1     (the last two 1s)
    closest_repeat([5, 2, 9, 2, 5])    -> 2     (the two 2s)
    closest_repeat([1, 2, 3])          -> -1
    Goal: O(n).
    """
    # TODO
    dic = {}
    best = -1
    for i, x in enumerate(nums):
        if x in dic:
            gap = i - dic[x]
            if best == -1 or gap < best:
                best = gap
        dic[x] = i
    return best


def best_split(nums: list[int]) -> int:
    """Cut nums into a non-empty left part nums[:i] and right part nums[i:].
    Return the i (1 <= i <= n - 1) that makes |sum(left) - sum(right)| smallest.
    If several i are equally good, return the smallest one. len(nums) >= 2.

    best_split([3, 1, 2, 4, 3]) -> 3     (3+1+2 = 6, 4+3 = 7, difference 1)
    best_split([1, -1])         -> 1
    best_split([2, 2, 2, 2])    -> 2
    Goal: O(n).
    """
    # TODO
    total = sum(nums)
    left_sum = 0
    best_i = 1
    best_diff = abs(total - 2 * nums[0])
    for i in range(1, len(nums)):
        left_sum += nums[i - 1]
        right_sum = total - left_sum
        diff = abs(left_sum - right_sum)
        if diff < best_diff:
            best_diff = diff
            best_i = i
    return best_i 


def count_pairs_in_range(nums: list[int], lo: int, hi: int) -> int:
    """Count pairs i < j with lo <= nums[i] + nums[j] <= hi.

    count_pairs_in_range([1, 4, 2, 7, 5], 6, 9) -> 6
        (1+5, 1+7, 4+2, 4+5, 2+5, 2+7)
    count_pairs_in_range([3, 3, 3], 6, 6)       -> 3
    Goal: O(n log n). You may sort nums.
    """
    nums.sort()
    def count_at_most(limit: int) -> int:
        count = 0
        left, right = 0, len(nums) - 1
        while left < right:
            if nums[left] + nums[right] <= limit:
                count += right - left
                left += 1
            else:
                right -= 1
        return count
    return count_at_most(hi) - count_at_most(lo - 1)


def clean_readings(readings: list[int]) -> int:
    """A sensor sends readings; -1 means "bad reading".
    In place: drop every -1, and when the same value repeats next to itself
    (after the -1s are dropped), keep only one copy.
    Return k; readings[:k] must hold the cleaned readings in order.

    r = [3, 3, -1, 3, 5, 5, -1, 2]
    clean_readings(r) -> 3, and r[:3] == [3, 5, 2]
    Goal: O(n) time and O(1) extra space (no new list).
    """
    # TODO
    slow = 0
    for fast in range(len(readings)):
        if readings[fast] != -1 and (slow == 0 or readings[fast] != readings[slow - 1]):
            readings[slow] = readings[fast]
            slow += 1

    return slow
