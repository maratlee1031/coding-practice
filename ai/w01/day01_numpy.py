# Day 1 — NumPy 陣列基礎
# 講義：lessons/day01_numpy_hash.html
# 每個 "# %%" 是一個儲存格：VS Code 裝了 Python 擴充功能後，可以按 Run Cell 逐段執行；
# 也可以直接 python day01_numpy.py 整份執行。
# %%
import time

import numpy as np

# %% 1. list vs ndarray 速度比較
py_list = list(range(1_000_000))
arr = np.arange(1_000_000)
# TODO: 分別計時 sum(x * x for x in py_list) 與 (arr * arr).sum()
t = time.perf_counter()
s1 = sum(x * x for x in py_list)
t1 = time.perf_counter() - t

t = time.perf_counter()
s2 = (arr * arr).sum()
t2 = time.perf_counter() - t
print(f"list : {t1*1000:.1f} ms")
print(f"numpy: {t2*1000:.1f} ms   快了約 {t1/t2:.0f} 倍")
print(s1 == s2)   # True

# %% 2. 建立陣列與屬性：shape / ndim / size / dtype / strides
rng = np.random.default_rng(42)
# TODO
M = rng.normal(loc=50, scale=10, size=(5, 4))

print(M.shape)   # (5, 4)
print(M.ndim)    # 2
print(M.size)    # 20
print(M.dtype)   # float64
print(M.reshape(2, 10).shape)
print(M.reshape(-1, 2).shape)

# %% 3. 索引：slice 是 view、fancy indexing 是 copy、boolean mask
a = np.arange(12).reshape(3, 4)
# TODO
print(a[1])
print(a[:, 3])
print(a[1:3, 2:4])
print(a[a % 3 == 0])

# %% 4. axis 與 keepdims
# TODO
scores = np.array([[80, 90, 70], [60, 75, 95], [88, 66, 77], [90, 85, 80]])
print(scores.mean(axis = 0))
print(scores.sum(axis = 1))
print(scores.sum(axis=1).argmax())

# %% 5. broadcasting：做出 3x3 乘法表、讓每列除以自己的總和
# TODO
arr = np.arange(1, 10)
print((arr[:, None] * arr[None, :]).shape)
scores = np.array([[80, 90, 70], [60, 75, 95], [88, 66, 77], [90, 85, 80]])
row_sum = (scores.sum(axis = 1))
print(scores / row_sum[:, None])
print((scores / row_sum[:, None]).sum(axis = 1))
print(scores / scores.sum(axis=1))

# %% 7. 主練習：特徵標準化
rng = np.random.default_rng(0)
X = rng.normal(loc=[10, -5, 100], scale=[2, 0.5, 30], size=(1000, 3))

mu = X.mean(axis=0)     # (a) TODO: 每個特徵的平均，shape (3,)
sigma = X.std(axis=0)  # (a) TODO: 每個特徵的標準差，shape (3,)
Z = (X - mu) / sigma      # (b) TODO: 標準化結果，shape (1000, 3)

# (c) 驗證
print(np.allclose(Z.mean(axis=0), 0), np.allclose(Z.std(axis=0), 1))

# (d) 加分：純 Python 迴圈版本並比較速度

# (e) 加分：min-max 正規化到 [0, 1]

# %%
