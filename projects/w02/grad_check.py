# Week 2 project: grad_check. Check a gradient you derived by hand against a numeric one.
# It uses all three AI lessons of this week:
#   Day 8  matrix @ vector, transpose        Day 10  derivatives, chain rule, gradient descent
#   Day 12 stable softmax, log-sum-exp, cross entropy
# Run one cell at a time with "Run Cell", or the whole file with:
#   python grad_check.py

# %%
import numpy as np
import matplotlib.pyplot as plt


def numeric_grad(f, w, h=1e-5):
    """Central difference for EVERY number in w (w can have any shape).
    Returns an array with the same shape as w.
    Hint: work on a float copy; w.size is how many numbers, wp.flat[i] is the i-th one."""
    w = np.array(w, dtype=float)
    grad = np.zeros_like(w)
    for i in range(w.size):
        wp = w.copy()
        wm = w.copy()
        wp.flat[i] += h
        wm.flat[i] -= h
        grad.flat[i] = (f(wp) - f(wm)) / (2 * h)
    return grad



def rel_error(a, b):
    """Largest relative difference: max of |a - b| / max(|a| + |b|, 1e-12)."""
    # TODO
    return np.max(abs(a - b) / np.maximum(np.abs(a) + np.abs(b), 1e-12))


def grad_check(f, grad_f, w):
    """Compare your formula grad_f(w) with numeric_grad(f, w). Small (< 1e-6) means OK."""
    # TODO
    return rel_error(grad_f(w), numeric_grad(f, w))



# %% Model 1: linear regression, L(w) = mean((X @ w - y) ** 2)
def mse_loss(w, X, y):
    r = X @ w - y
    return np.mean(r ** 2)


def mse_grad(w, X, y):
    """TODO: the gradient of mse_loss with respect to w, shape (d,).
    Derive it on paper first (the page shows how)."""
    n = len(y)
    return 2 / n * X.T @ (X @ w - y)



def mse_grad_buggy(w, X, y):
    """A wrong gradient (the 2 is missing). grad_check must catch it. Do not fix."""
    n = len(y)
    return 1 / n * X.T @ (X @ w - y)


# %% Model 2: softmax + cross entropy for one example with correct class t
def logsumexp(z):
    m = np.max(z)
    return m + np.log(np.sum(np.exp(z - m)))


def softmax(z):
    e = np.exp(z - np.max(z))
    return e / np.sum(e)


def ce_loss(z, t):
    """-log softmax(z)[t], written with log-sum-exp so it never overflows."""
    return -(z[t] - logsumexp(z))


def ce_grad(z, t):
    """TODO: the gradient of ce_loss with respect to z, shape like z.
    Derive it on paper first (the page shows how)."""
    p = softmax(z)
    p[t] -= 1.0
    return p


# %% Checks
def check(name, ok):
    print(f"[{'PASS' if ok else 'FAIL'}] {name}")


def safe(fn):
    try:
        return fn()
    except Exception as e:
        print("   error:", type(e).__name__, e)
        return None


rng = np.random.default_rng(2)
X = rng.normal(size=(50, 3))
y = rng.normal(size=50)
w0 = rng.normal(size=3)
z0 = np.array([1000.0, 1001.0, 999.0, 1002.5])

W = np.arange(6.0).reshape(2, 3)
g = safe(lambda: numeric_grad(lambda v: np.sum(v ** 2), W))
check("1 numeric_grad (any shape)", g is not None and g.shape == (2, 3) and np.allclose(g, 2 * W))

e1 = safe(lambda: rel_error(np.array([1.0, 2.0]), np.array([1.0, 2.0])))
e2 = safe(lambda: rel_error(np.array([1.0, 0.0]), np.array([3.0, 0.0])))
check("2 rel_error", e1 is not None and e2 is not None and e1 == 0 and np.isclose(e2, 0.5))

e3 = safe(lambda: grad_check(lambda v: mse_loss(v, X, y), lambda v: mse_grad(v, X, y), w0))
check("3 mse_grad passes", e3 is not None and e3 < 1e-6)

e4 = safe(lambda: grad_check(lambda v: mse_loss(v, X, y), lambda v: mse_grad_buggy(v, X, y), w0))
check("4 buggy gradient is caught", e4 is not None and e4 > 1e-2)

e5 = safe(lambda: grad_check(lambda v: ce_loss(v, 2), lambda v: ce_grad(v, 2), z0))
check("5 ce_grad passes (logits near 1000)", e5 is not None and e5 < 1e-6)
print("rel errors:", e3, e4, e5)

# %% Use it: gradient descent on a real problem, plus "how small should h be?"
# (a) Data made with true w = [2, -3, 0.5]. Start from w = zeros and do 100 steps of
#     w = w - 0.1 * mse_grad(w, Xd, yd), appending the new loss after every step.
# (b) For every h in hs: |central difference of np.exp at x = 1 - np.e| (the true answer is e).
# (c) Draw both and save week2_grad.png.
rng = np.random.default_rng(3)
Xd = rng.normal(size=(200, 3))
w_true = np.array([2.0, -3.0, 0.5])
yd = Xd @ w_true + rng.normal(0, 0.1, size=200)

w = np.zeros(3)
losses = [mse_loss(w, Xd, yd)]
# TODO (a): the loop
for _ in range(100):
    w -= 0.1 * mse_grad(w, Xd, yd)
    losses.append(mse_loss(w, Xd, yd))

print("learned w:", np.round(w, 3))
check("6 gradient descent finds w_true", np.allclose(w, w_true, atol=0.05))

hs = np.logspace(-12, 0, 49)
errs = [abs((np.exp(1.0 + h) - np.exp(1.0 - h)) / (2 * h) - np.e) for h in hs]   # TODO (b)

# TODO (c): fig, axes = plt.subplots(1, 2, figsize=(11, 4))
# axes[0]: plot losses, y axis in log scale (set_yscale("log")), title and labels
# axes[1]: axes[1].loglog(hs, errs, "o-", markersize=3), a red dashed line at h = 1e-5
# then plt.tight_layout(), plt.savefig("week2_grad.png", dpi=150), plt.show()
fig, axes = plt.subplots(1, 2, figsize=(11, 4))

axes[0].plot(losses)
axes[0].set_yscale("log")
axes[0].set_title("MSE Loss over Steps")
axes[0].set_xlabel("Step")
axes[0].set_ylabel("Loss (log scale)")

axes[1].loglog(hs, errs, "o-", markersize=3)
axes[1].axvline(1e-5, color="red", linestyle="--", label="h = 1e-5")
axes[1].set_title("Numeric Grad Error vs Step Size h")
axes[1].set_xlabel("h")
axes[1].set_ylabel("Absolute Error")
axes[1].legend()

plt.tight_layout()
plt.savefig("week2_grad.png", dpi=150)
plt.show()
