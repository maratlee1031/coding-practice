# Day 3 - Vectorization and matrix operations
# Lesson: lessons/day03_vectorize_prefix.html
# Run one cell at a time with "Run Cell". Run the import cell first.

# %%
import time
import numpy as np

# %% 1. Dot product: multiply element-wise, then add everything up
a = np.array([1, 2, 3])
b = np.array([4, 5, 6])
# TODO: print a * b, (a * b).sum(), np.dot(a, b), a @ b  (expected [4 10 18], 32, 32, 32)
a = np.array([1, 2, 3])
b = np.array([4, 5, 6])
print(a * b)            # [ 4 10 18]   Day 1 學的：逐元素相乘
print((a * b).sum())    # 32           再加起來 = 內積
print(np.dot(a, b))     # 32           NumPy 的內積函式
print(a @ b)            # 32           @ 是矩陣乘法運算子，用在兩個向量上就是內積


# %% 2. Matrix multiplication and the shape rule (m, n) @ (n, p) -> (m, p)
A = np.array([[1, 2], [3, 4]])
B = np.array([[5, 6], [7, 8]])
# TODO: print A @ B and A * B and see that they are different
#       expected A @ B = [[19 22] [43 50]], A * B = [[ 5 12] [21 32]]
# TODO: predict the shape first, then print (np.ones((2, 3)) @ np.ones((3, 4))).shape
# TODO: try np.ones((2, 3)) @ np.ones((2, 3)) and read the error message
A = np.array([[1, 2], [3, 4]])
B = np.array([[5, 6], [7, 8]])
print(A @ B)     # [[19 22] [43 50]]   矩陣乘法
print(A * B)     # [[ 5 12] [21 32]]   逐元素相乘，完全不一樣！

print((np.ones((2, 3)) @ np.ones((3, 4))).shape)   # (2, 4)
np.ones((2, 2)) @ np.ones((2, 3))                  # ValueError

# %% 3. A linear layer: Y = X @ W + b  (this is what every neural network layer does)
rng = np.random.default_rng(0)
X = rng.normal(size=(4, 3))   # 4 samples, 3 features
W = rng.normal(size=(3, 5))   # 3 inputs -> 5 outputs
bias = np.array([0.5, -1.0, 2.0, 0.0, -0.5])   # 5 outputs
# TODO: compute Y = X @ W + bias and print Y.shape  (expected (4, 5))
print((X @ W + bias).shape)   # (4, 5)

# %% 4. einsum: write the index pattern, NumPy does the loops
# TODO: print np.einsum("i,i->", a, b)          (expected 32, same as a @ b)
# TODO: print np.einsum("ij,jk->ik", A, B)      (expected same as A @ B)
# TODO: print np.einsum("ij->ji", A)            (expected the transpose A.T)
print(np.einsum("i,i->", a, b))          # 32          內積
print(np.einsum("ij,jk->ik", A, B))      # [[19 22] [43 50]]  矩陣乘法
print(np.einsum("ij->ji", A))            # [[1 3] [2 4]]      轉置
print(np.einsum("ij->i", A))             # [3 7]              每一列加總

# %% 5. Loop vs vectorized matrix multiplication
def matmul_loop(A, B):
    n, k = A.shape
    k2, m = B.shape
    C = np.zeros((n, m))
    for i in range(n):              # C 的每一列
        for j in range(m):          # C 的每一欄
            s = 0.0
            for t in range(k):      # 內積：沿著中間那一維加總
                s += A[i, t] * B[t, j]
            C[i, j] = s
    return C


P = rng.normal(size=(100, 100))
Q = rng.normal(size=(100, 100))
# TODO: time matmul_loop(P, Q) and P @ Q with time.perf_counter(),
#       print both times in ms, the speed-up, and np.allclose(loop_result, P @ Q)
time_start = time.perf_counter()
matmul_loop(P, Q)
loop_time = time.perf_counter() - time_start

time_start = time.perf_counter()
P @ Q
vectorized_time = time.perf_counter() - time_start
print(f"Loop time: {loop_time * 1000:.2f} ms")
print(f"Vectorized time: {vectorized_time * 1000:.2f} ms")
print(f"Speed-up: {loop_time / vectorized_time:.2f}x")
print(f"Results match: {np.allclose(matmul_loop(P, Q), P @ Q)}")




# %% 6. Main exercise: distance matrix between two sets of 2D points
rng = np.random.default_rng(1)
pts_a = rng.uniform(0, 10, size=(500, 2))   # N = 500 points
pts_b = rng.uniform(0, 10, size=(400, 2))   # M = 400 points


def dist_loop(A, B):
    D = np.zeros((len(A), len(B)))
    for i in range(len(A)):
        for j in range(len(B)):
            dx = A[i, 0] - B[j, 0]
            dy = A[i, 1] - B[j, 1]
            D[i, j] = (dx * dx + dy * dy) ** 0.5
    return D


D_loop = dist_loop(pts_a, pts_b)

diff = pts_a[:, None, :] - pts_b[None, :, :]  # (a) TODO: shape (500, 400, 2), use [:, None, :] and [None, :, :]
D = np.sqrt(np.sum(diff**2, axis=2))  # (b) TODO: shape (500, 400), D[i, j] = distance from pts_a[i] to pts_b[j]

# (c) check
# print(diff.shape, D.shape, np.allclose(D, D_loop))
print(diff.shape)
#print(diff)  # (500, 400, 2)
print(D.shape)
#print(D)     # (500, 400)
print(np.allclose(D, D_loop))  # True

# (d) bonus: which pair of points is the closest? use D.argmin() and np.unravel_index
i, j = np.unravel_index(D.argmin(), D.shape)
print(f"Closest pair of points: {i}, {j}, Distance: {D[i, j]}")

# (e) bonus: time dist_loop vs your vectorized version

# %%
