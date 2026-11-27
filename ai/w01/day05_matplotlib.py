# Day 5 - Drawing data with Matplotlib
# Lesson: lessons/day05_matplotlib_3sum.html
# Run one cell at a time with "Run Cell". Run the import cell first.

# %%
import numpy as np
import matplotlib.pyplot as plt

# %% 1. Line plot: sin and cos
x = np.linspace(0, 2 * np.pi, 100)
# TODO: plot sin(x) and cos(x) in one figure, with a label for each line
plt.plot(x, np.sin(x), label="sin(x)")
plt.plot(x, np.cos(x), label="cos(x)")
plt.plot(x, np.sin(2 * x), linestyle="--", label="sin(2x)")  # 加上虛線樣式更好區分
# TODO: add a title, x label, y label, grid and legend, then plt.show()
plt.title("Sine and cosine and sin(2x)")
plt.xlabel("x")
plt.ylabel("y")
plt.grid(True)
plt.legend()
plt.show()

# %% 2. Training curve: the plot you will draw most often in AI
epochs = np.arange(1, 21)
train_loss = 2.0 * np.exp(-epochs / 5) + 0.05
val_loss = 2.0 * np.exp(-epochs / 5) + 0.15 + 0.0015 * epochs ** 2
# TODO: plot both curves (train "o-", validation "s--") with labels and a legend
plt.plot(epochs, train_loss, "o-", label = "train")
plt.plot(epochs, val_loss, "rs--", label = "validation")
plt.legend()
plt.title("Training and Validation Loss")
plt.xlabel("Epochs")
plt.ylabel("Loss")
print("Epoch with smallest validation loss:", np.argmin(val_loss) + 1)
plt.axvline(epochs[np.argmin(val_loss)], color="gray", linestyle=":")
plt.show()
# TODO: print the epoch with the smallest val_loss  (hint: np.argmin, expected 12)


# %% 3. Scatter plot: two numbers per point
hours = np.array([1, 2, 3, 4, 5, 6, 7, 8])
score = np.array([45, 50, 58, 62, 70, 74, 83, 88])
# TODO: scatter hours vs score, with axis labels
plt.scatter(hours, score)
plt.scatter([2], [95], color="red", s=100, label="Outlier (2, 95)")
plt.legend()
plt.title("Hours vs Score")
plt.xlabel("Hours")
plt.ylabel("Score")
plt.show()

# %% 4. Histogram: how are the values distributed?
rng = np.random.default_rng(0)
z = rng.normal(size=10000)
# TODO: print z.mean() and z.std()  (close to 0 and 1)
print("Mean:", z.mean(), "Std Dev:", z.std())
# TODO: plt.hist(z, bins=50) and add a red dashed vertical line at the mean
plt.hist(z, bins = 50)
plt.axvline(z.mean(), color="red", linestyle="--", label="mean")
plt.xlabel("Value")
plt.ylabel("Count")
plt.legend()
plt.show()

# %% 5. imshow: a 2D array is an image
img = np.zeros((8, 8))
# TODO: set img[2, 2], img[2, 5] and img[5, 2:6] to 1, then show it with cmap="gray"
img[2, 2] = 1
img[2, 5] = 1
img[5, 2:6] = 1
# TODO: which index is the row and which is the column?
img[4, 1] = 1
img[4, 6] = 1
plt.imshow(img.T, cmap="gray")
plt.colorbar()
plt.show()


# %% 6. Subplots: several plots in one figure
# TODO: fig, axes = plt.subplots(1, 3, figsize=(12, 3.5))
#       axes[0]: line plot of sin, axes[1]: histogram of z, axes[2]: image img
#       give each one a title with axes[i].set_title(...)
fig, axes = plt.subplots(1, 3, figsize=(12, 3.5))
axes[0].plot(x, np.sin(x))
axes[0].set_title("sin(x)")
axes[1].hist(z, bins=50)
axes[1].set_title("normal values")
axes[2].imshow(img, cmap="gray")
axes[2].set_title("image")
plt.tight_layout()
plt.show()

# %% 7. Main exercise: two clouds of points, and your first classifier
rng = np.random.default_rng(0)
n = 200
mean0 = np.array([0.0, 0.0])
mean1 = np.array([5.0, 5.0])

# (a) make the two clouds, both with shape (200, 2). Print both shapes.
#     X0: standard normal points + mean0
#     X1: standard normal points + mean1   (make X0 first, then X1)
# TODO
X0 = rng.normal(size=(n, 2)) + mean0
X1 = rng.normal(size=(n, 2)) + mean1
print("X0 shape:", X0.shape)
print("X1 shape:", X1.shape)    
# (b) scatter X0 and X1 in two colors with labels, then a legend.
# TODO
plt.scatter(X0[:, 0], X0[:, 1], color="blue", label="Cloud 0")
plt.scatter(X1[:, 0], X1[:, 1], color="orange", label="Cloud 1")
plt.legend()
plt.show()

# (c) compute the real center of each cloud with .mean(axis=0) -> c0, c1
#     and draw both on the same plot with marker="X", s=200, color="black".
# TODO
c0 = X0.mean(axis=0)
c1 = X1.mean(axis=0)
plt.scatter(X0[:, 0], X0[:, 1], color="blue", label="Cloud 0")
plt.scatter(X1[:, 0], X1[:, 1], color="orange", label="Cloud 1")
plt.scatter(c0[0], c0[1], marker="X", s=200, color="black", label="Center 0")
plt.scatter(c1[0], c1[1], marker="X", s=200, color="black", label="Center 1")
plt.legend()
plt.show()

# (d) stack the clouds: X = np.vstack([X0, X1]), shape (400, 2)
#     labels:           y = np.array([0] * n + [1] * n)
#     d0 = squared distance from every point to c0, shape (400,)
#     d1 = squared distance from every point to c1
#     pred = 1 where d1 < d0, otherwise 0
#     print the accuracy (expected 0.9575) and how many are wrong (expected 17)
# TODO
X = np.vstack([X0, X1])                    # (400, 2)
y = np.array([0] * n + [1] * n)            # (400,)  the correct answers
d0 = ((X - c0) ** 2).sum(axis=1)           # (400,)
d1 = ((X - c1) ** 2).sum(axis=1)           # (400,)
pred = (d1 < d0).astype(int)                # (400,)  the predicted answers
accuracy = (pred == y).mean()
num_wrong = (pred != y).sum()
print("Accuracy:", accuracy)
print("Number of wrong predictions:", num_wrong)


# (e) draw the plot again and circle the points that were predicted wrong
#     (hint: wrong = pred != y, then X[wrong])
# TODO
c0 = X0.mean(axis=0)
c1 = X1.mean(axis=0)
plt.scatter(X0[:, 0], X0[:, 1], color="blue", label="Cloud 0")
plt.scatter(X1[:, 0], X1[:, 1], color="orange", label="Cloud 1")
plt.scatter(c0[0], c0[1], marker="X", s=200, color="black", label="Center 0")
plt.scatter(c1[0], c1[1], marker="X", s=200, color="black", label="Center 1")
wrong = pred != y                          # 400 True / False
plt.scatter(X[wrong, 0], X[wrong, 1], s=120, facecolors="none",edgecolors="red", label="wrong")
plt.legend()

# (f) save the figure: plt.savefig("day05_clouds.png", dpi=150)  BEFORE plt.show()
# TODO
plt.savefig("day05_clouds.png", dpi=150)
plt.show()

# %%
