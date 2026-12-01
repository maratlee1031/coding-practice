# Day 10 - Calculus for machine learning
# Lesson: lessons/day10_calculus_prefix.html
# Run one cell at a time with "Run Cell". Run the import cell first.

# %%
import numpy as np
import matplotlib.pyplot as plt

# %% 1. A derivative is a slope
def f(x):
    return x ** 2

# TODO: for h in [0.1, 0.01, 0.001], print the forward slope (f(3 + h) - f(3)) / h
#       (expected about 6.1, 6.01, 6.001)
# TODO: for the same h, print the central slope (f(3 + h) - f(3 - h)) / (2 * h)
#       (expected about 6.0 every time)
# TODO: plot f on np.linspace(0, 5, 100) and the tangent line y = 9 + 6 * (x - 3)
# TODO: 印出兩種斜率。再用 Day 5 的 plt.plot 畫出曲線和切線（切線用 "--"），在 (3, 9) 用 scatter 畫一個紅點。
for h in [0.1, 0.01, 0.001]:
    print((f(3 + h) - f(3)) / h)        # 6.1  6.01  6.001
for h in [0.1, 0.01, 0.001]:
    print((f(3 + h) - f(3 - h)) / (2 * h))   # 6.000000000000005 ...
plt.plot(np.linspace(0, 5, 100), f(np.linspace(0, 5, 100)))
plt.plot(np.linspace(0, 5, 100), 9 + 6 *(np.linspace(0, 5, 100) - 3), '--')
plt.scatter(3, 9, color='red')
plt.show()


# %% 2. A numeric derivative you can reuse
def numeric_derivative(f, x, h=1e-5):
    return (f(x + h) - f(x - h)) / (2 * h)


print(numeric_derivative(lambda x: x ** 3, 2.0))   # expected about 12
print(numeric_derivative(np.exp, 0.0))             # expected about 1
print(numeric_derivative(np.log, 2.0))             # expected about 0.5


# %% 3. Gradient descent in 1D: walk downhill
def g(x):
    return (x - 3) ** 2


def dg(x):
    # TODO: the derivative of (x - 3)^2, written by hand
    return 2 * (x - 3)


# TODO: start at x = 0.0, repeat 20 times: x = x - 0.1 * dg(x)
#       keep every x in a list `path`, print path[:4] and path[-1]
#       (expected [0.0, 0.6, 1.08, 1.464] ... and about 2.965)
# TODO: try lr = 0.9 and lr = 1.1 instead of 0.1 and print the last x
# TODO: plot g and the points of path on top of it
x = 0.0
path = [x]
for _ in range(20):
    x = x - 0.1 * dg(x)
    path.append(x)
p = np.array(path)    
print(path[:4], path[-1])
plt.plot(p, g(p), "o-")

# %% 4. Partial derivatives and the gradient
def F(v):
    x, y = v
    return x ** 2 + 3 * y ** 2


def numeric_grad(F, v, h=1e-5):
    v = np.array(v, dtype=float)
    grad = np.zeros_like(v)
    for i in range(len(v)):
        e = np.zeros_like(v)
        e[i] = h
        grad[i] = (F(v + e) - F(v - e)) / (2 * h)
    return grad

print(numeric_grad(F, [1.0, 2.0]))     # [ 2. 12.]



# %% 5. Chain rule
def h_of_x(x):
    return (3 * x + 1) ** 2


# TODO: by hand, the derivative is 2 * (3x + 1) * 3. Print it at x = 1  (expected 24)
# TODO: print numeric_derivative(h_of_x, 1.0) and compare
print(2 * (3 * 1 + 1) * 3)                    # 24
print(numeric_derivative(h_of_x, 1.0))        # 24.000000000068408

# %% 6. Main exercise: the derivative of a loss
x_data = 2.0
y_data = 6.0


def loss(w):
    return (w * x_data - y_data) ** 2


def dloss(w):
    # TODO: write the derivative you worked out on paper
    return 2 * (w * x_data - y_data) * x_data


# (a) TODO: for w in [0.0, 1.0, 2.5, 3.0, 4.0], print dloss(w) and numeric_derivative(loss, w)
#           (expected -24, -16, -4, 0, 8)
for w in [0.0, 1.0, 2.5, 3.0, 4.0]:
    print(dloss(w), numeric_derivative(loss, w))    
# (b) TODO: gradient descent: w = 0.0, 15 steps, lr = 0.05, keep ws and losses
#           print ws[:5] and ws[-1]  (expected [0.0, 1.2, 1.92, 2.352, 2.6112] ... about 2.9986)
w = 0.0
ws = [w]
losses = [loss(w)]
for _ in range(15):
    w = w - 0.05 * dloss(w)
    ws.append(w)
    losses.append(loss(w))
print(ws[:5], ws[-1])
# (c) TODO: 1 x 2 subplots: left = loss(w) curve with the ws path on it, right = losses by step
#           save as day10_loss.png
plt.subplot(1, 2, 1)
plt.plot(np.linspace(0, 4, 100), loss(np.linspace(0, 4, 100)))
plt.plot(ws, losses, "o-")
plt.subplot(1, 2, 2)
plt.plot(losses, "o-")
plt.savefig("day10_loss.png") 

# (d) Many data points: mean squared error
xv = np.array([1.0, 2.0, 3.0, 4.0])
yv = np.array([3.2, 5.8, 9.1, 12.1])
# TODO: L(w) = np.mean((w * xv - yv) ** 2), dL(w) = np.mean(2 * (w * xv - yv) * xv)
#       check dL(1.0) against numeric_derivative  (expected -30.25)
#       50 steps of gradient descent from w = 0.0 with lr = 0.01  (expected about 3.016)
xv = np.array([1.0, 2.0, 3.0, 4.0])
yv = np.array([3.2, 5.8, 9.1, 12.1])
L = lambda w: np.mean((w * xv - yv) ** 2)
dL = lambda w: np.mean(2 * (w * xv - yv) * xv)
print(dL(1.0), numeric_derivative(L, 1.0))   # -30.25  -30.250000000187068

# %%
