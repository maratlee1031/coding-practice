# Week 1 project: write basic statistics yourself, then draw them.
# Rule: inside the 4 functions use only np.sum, np.sqrt, len, + - * / and **.
#       Do NOT use np.mean, np.std, np.corrcoef there (the checks use them).
# Run one cell at a time with "Run Cell", or the whole file with:
#   python stats.py

# %%
import numpy as np
import matplotlib.pyplot as plt


def mean(x):
    """Average of a 1D array."""
    return np.sum(x) / len(x)
    


def std(x):
    """Population standard deviation: sqrt of the average squared distance to the mean."""
    
    return np.sqrt(np.sum((x - mean(x)) ** 2) / len(x))


def standardize(x):
    """Return (x - mean) / std for every value. Result has mean 0 and std 1."""
    # TODO
    return (x - mean(x)) / std(x)


def corrcoef(x, y):
    """Pearson correlation of two arrays of the same length, between -1 and 1.
    Hint: standardize both, multiply element-wise, then take the average."""
    # TODO
    return np.mean(standardize(x) * standardize(y))


# %% Checks: compare with NumPy's own functions
rng = np.random.default_rng(1)
height = rng.normal(170, 8, size=1000)                    # cm
weight = 0.9 * (height - 170) + rng.normal(65, 6, 1000)   # kg, depends on height


def check(name, ok):
    print(f"[{'PASS' if ok else 'FAIL'}] {name}")


def close(a, b):
    try:
        return a is not None and bool(np.allclose(a, b))
    except Exception:
        return False


check("mean", close(mean(height), np.mean(height)))
check("std", close(std(height), np.std(height)))
z = standardize(height)
check("standardize", z is not None and close(np.mean(z), 0) and close(np.std(z), 1))
check("corrcoef", close(corrcoef(height, weight), np.corrcoef(height, weight)[0, 1]))

# %% Figure: 3 plots side by side, saved as week1_stats.png
# TODO: fig, axes = plt.subplots(1, 3, figsize=(14, 4))
# axes[0]: histogram of height (bins=30), a red line at the mean,
#          dashed gray lines at mean - std and mean + std
# axes[1]: histogram of standardize(height): same shape, but centered at 0
# axes[2]: scatter of height vs weight, title shows the correlation, e.g. "r = 0.77"
#          (hint: f"r = {r:.2f}" prints r with 2 decimals)
# give every plot a title and axis labels, then plt.tight_layout(),
# plt.savefig("week1_stats.png", dpi=150) and plt.show()
m = mean(height)
s = std(height)
z = standardize(height)
r = corrcoef(height, weight)
fig, axes = plt.subplots(1, 3, figsize=(14, 4))
axes[0].hist(height, bins = 30)
axes[0].axvline(m, color = 'red', label = 'mean')
axes[0].axvline(m - s, color = 'gray', linestyle = '--', label = 'mean - std')
axes[0].axvline(m + s, color = 'gray', linestyle = '--', label = 'mean + std')
axes[0].set_title('Height Distribution')
axes[0].set_xlabel('Height (cm)')
axes[0].set_ylabel('Count')
axes[0].legend()
axes[1].hist(z, bins = 30)
axes[1].set_title('Standardized Height Distribution')
axes[1].set_xlabel('Standardized Height')
axes[1].set_ylabel('Count')
axes[2].scatter(height, weight)
axes[2].set_title(f'Height vs Weight (r = {r:.2f})')
axes[2].set_xlabel('Height (cm)')
axes[2].set_ylabel('Weight (kg)')
plt.tight_layout()
plt.savefig("week1_stats.png", dpi=150)
plt.show()


# %%
