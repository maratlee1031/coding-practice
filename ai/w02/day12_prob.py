# Day 12 - Probability and statistics for machine learning
# Lesson: lessons/day12_prob_stack.html
# Run one cell at a time with "Run Cell". Run the import cell first.

# %%
import numpy as np
import matplotlib.pyplot as plt

# %% 1. Mean, variance, standard deviation
x = np.array([2, 4, 4, 4, 5, 5, 7, 9])

# TODO: compute the mean by hand: np.sum(x) / len(x)                  (expected 5.0)
# TODO: compute the variance by hand: mean of (x - mean) ** 2          (expected 4.0)
# TODO: std = np.sqrt(variance)                                        (expected 2.0)
# TODO: compare with np.mean(x), np.var(x), np.std(x)
# TODO: print np.var(x, ddof=1) and np.std(x, ddof=1)                  (expected 4.571..., 2.138...)
mean = np.sum(x) / len(x)                   # 5.0
var = np.sum((x - mean) ** 2) / len(x)      # 4.0
std = np.sqrt(var)  
print(mean, var, std)                        # 5.0 4.0 2.0
print(np.mean(x), np.var(x), np.std(x))     # 5.0 4.0 2.0
print(np.var(x, ddof=1), np.std(x, ddof=1)) # 4.571428571428571 2.138089935299395

# %% 2. The normal distribution
rng = np.random.default_rng(0)
h = rng.normal(170, 8, size=100000)
print(h.mean(), h.std()) 

def normal_pdf(x, mu, sigma):
    # TODO: exp(-(x - mu)^2 / (2 sigma^2)) / (sigma * sqrt(2 pi))
    return np.exp(-(x - mu) ** 2 / (2 * sigma ** 2)) / (sigma * np.sqrt(2 * np.pi))
    
print(normal_pdf(170.0, 170, 8))
for k in [1, 2, 3]:
    frac = np.mean(np.abs(h - 170) < k * 8)
    print(f"Within {k} sigma: {frac:.4f}")

print(np.mean(np.abs(h - 170) < 8))     # 0.684   within 1 sigma
print(np.mean(np.abs(h - 170) < 16))    # 0.9546  within 2 sigma
print(np.mean(np.abs(h - 170) < 24))    # 0.997   within 3 sigma
print(np.mean(h > 186))                 # 0.0226  taller than mu + 2 sigma

# TODO: h = rng.normal(170, 8, size=100000)    (heights in cm)
# TODO: print h.mean() and h.std()             (expected about 170 and 8)
# TODO: print the fraction of h within 1, 2, 3 sigma of 170
#       np.mean(np.abs(h - 170) < 8)  ->  about 0.68, 0.95, 0.997
# TODO: print np.mean(h > 186)                 (about 0.023)
# TODO: plt.hist(h, bins=60, density=True), then plot normal_pdf on np.linspace(130, 210, 300)
# print(normal_pdf(170.0, 170, 8))             # expected about 0.0499
plt.hist(h, bins=60, density=True, alpha=0.6, color='steelblue', label='Simulated Heights (n=100,000)')

x = np.linspace(130, 210, 300)
plt.plot(x, normal_pdf(x, 170, 8), color='crimson', linewidth=2, label='Normal PDF (μ=170, σ=8)')

plt.title('Height Distribution vs. Theoretical Normal PDF')
plt.xlabel('Height (cm)')
plt.ylabel('Density')
plt.legend()
plt.grid(True, alpha=0.3)
plt.show()

# %% 3. Bayes' rule: a positive test result
p_d = 0.01      # P(disease): 1 person in 100 is sick
sens = 0.99     # P(positive | disease)
fpr = 0.05      # P(positive | healthy), the false positive rate

# TODO: p_pos = P(positive) = sens * p_d + fpr * (1 - p_d)            (expected 0.0594)
# TODO: p_d_given_pos = sens * p_d / p_pos                            (expected about 0.167)
# TODO: simulate 1,000,000 people with rng = np.random.default_rng(1):
#       sick = rng.random(N) < p_d
#       pos = np.where(sick, rng.random(N) < sens, rng.random(N) < fpr)
#       print (sick & pos).sum() / pos.sum()                          (about 0.167)
# TODO: a second positive test: use p_d_given_pos as the new prior     (expected about 0.798)
p_pos = sens * p_d + fpr * (1 - p_d)     # 0.0594
p_d_given_pos = sens * p_d / p_pos       # 0.16666...

rng = np.random.default_rng(1)
N = 1_000_000
sick = rng.random(N) < p_d
pos = np.where(sick, rng.random(N) < sens, rng.random(N) < fpr)
print(sick.sum(), pos.sum(), (sick & pos).sum())   # 10035 59370 9936
print((sick & pos).sum() / pos.sum())             # 0.1673...

# %% 4. Softmax: scores -> probabilities
def softmax_naive(z):
    e = np.exp(z)
    return e / np.sum(e)


def softmax(z):
    # TODO: subtract np.max(z) first, then the same two lines as softmax_naive
    z = z - np.max(z)
    e = np.exp(z)
    return e / np.sum(e)


print(softmax_naive(np.array([1.0, 2.0, 3.0])))        # [0.09  0.2447  0.6652]
print(softmax_naive(np.array([1000.0, 1001.0, 1002.0])))   # [nan nan nan] + overflow warning
print(softmax(np.array([1000.0, 1001.0, 1002.0])))     # [0.09  0.2447  0.6652]
print(softmax(np.array([-1000.0, -999.0, -998.0])))    # [0.09  0.2447  0.6652]


# %% 5. log-sum-exp and a first look at cross entropy
def logsumexp(z):
    # TODO: m = max of z; return m + log(sum(exp(z - m)))
    m = np.max(z)
    return m + np.log(np.sum(np.exp(z - m)))

z = np.array([1000.0, 1001.0, 1002.0])
print(logsumexp(z))          # 1002.4076059644444
print(z - logsumexp(z))      # [-2.40760596 -1.40760596 -0.40760596]  = log softmax

# print(logsumexp(np.array([1000.0, 1001.0, 1002.0])))   # 1002.4076...
logits = np.array([2.0, 1.0, 0.1])
# TODO: p = softmax(logits); print p                      ([0.659 0.242 0.0986])
# TODO: print -np.log(p[0]) and -(logits[0] - logsumexp(logits))   (both 0.4170)
logits = np.array([2.0, 1.0, 0.1])
p = softmax(logits)                       # [0.659 0.242 0.0986]
print(-np.log(p[0]))                      # 0.4170
print(-(logits[0] - logsumexp(logits)))   # 0.4170  same, never overflows

# %% 6. Main exercise: softmax for a whole batch, and temperature
def softmax_rows(Z):
    # Z has shape (batch, classes). Softmax every row separately.
    # TODO: subtract the max of each row (axis=1, keepdims=True)
    # TODO: exp, then divide by the sum of each row (axis=1, keepdims=True)
    Z = Z - np.max(Z, axis=1, keepdims=True)
    e = np.exp(Z)
    return e / np.sum(e, axis=1, keepdims=True)


Z = np.array([[1.0, 2.0, 3.0],
              [1000.0, 1001.0, 1002.0],
              [-1000.0, -999.0, -998.0]])
P = softmax_rows(Z)
print(P)                 # three identical rows: [0.09 0.2447 0.6652]
print(P.sum(axis=1))     # [1. 1. 1.]

names = ["cat", "dog", "fox", "car"]
scores = np.array([2.0, 1.0, 0.5, -1.0])
# TODO: for T in [0.5, 1.0, 2.0]: q = softmax(scores / T), print np.round(q, 3)
#       T=0.5 -> [0.842 0.114 0.042 0.002]
#       T=1.0 -> [0.609 0.224 0.136 0.03 ]
#       T=2.0 -> [0.434 0.263 0.205 0.097]
# TODO: plt.subplots(1, 3, figsize=(10, 3), sharey=True), one bar chart per T,
#       ax.set_title(f"T = {T}"), ax.set_ylim(0, 1)
# TODO: plt.savefig("day12_softmax.png", dpi=150)
fig, axes = plt.subplots(1, 3, figsize=(10, 3), sharey=True)
for ax, T in zip(axes, [0.5, 1.0, 2.0]):
    q = softmax(scores / T)
    print(T, np.round(q, 3))
    ax.bar(names, q)
    ax.set_title(f"T = {T}")
    ax.set_ylim(0, 1)
axes[0].set_ylabel("probability")
plt.tight_layout()
plt.savefig("day12_softmax.png", dpi=150)
plt.show()
# %%
