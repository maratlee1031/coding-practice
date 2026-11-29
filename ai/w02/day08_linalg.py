# Day 8 - Linear algebra for machine learning
# Lesson: lessons/day08_linalg_window.html
# Run one cell at a time with "Run Cell". Run the import cell first.

# %%
import numpy as np
import matplotlib.pyplot as plt

# %% 1. Dot product
a = np.array([1, 2, 3])
b = np.array([4, 5, 6])
# TODO: print a * b             (element by element, expected [ 4 10 18])
# TODO: print np.sum(a * b)     (expected 32)
# TODO: print np.dot(a, b) and a @ b   (both 32)
print(a * b)
print(np.sum(a * b))
print(np.dot(a, b))
print(a @ b)


# %% 2. Length of a vector: L2 and L1 norm
v = np.array([3, -4])
# TODO: L2 norm by hand: np.sqrt(np.sum(v ** 2))   (expected 5.0)
# TODO: L2 norm with np.linalg.norm(v)             (expected 5.0)
# TODO: L1 norm by hand: np.sum(np.abs(v))         (expected 7)
# TODO: L1 norm with np.linalg.norm(v, 1)          (expected 7.0)
# TODO: unit vector u = v / np.linalg.norm(v), print u and its length (expected [ 0.6 -0.8] and 1.0)
print(np.sqrt(np.sum(v ** 2)))
print(np.linalg.norm(v))
print(np.sum(np.abs(v)))
print(np.linalg.norm(v, 1))
u = v / np.linalg.norm(v)
print(u)
print(np.linalg.norm(u))

# %% 3. Cosine similarity of two vectors
def cos_sim(a, b):
    # TODO: return a @ b divided by (length of a) * (length of b)
    return a @ b / (np.linalg.norm(a) * np.linalg.norm(b))


p = np.array([1.0, 0.0])
q = np.array([1.0, 1.0])
print(cos_sim(p, q))                                # expected 0.7071...
print(np.degrees(np.arccos(cos_sim(p, q))))         # expected 45.0...
print(cos_sim(np.array([1.0, 2.0]), np.array([10.0, 20.0])))   # same direction: about 1
print(cos_sim(np.array([1.0, 0.0]), np.array([0.0, 1.0])))     # 90 degrees: 0
print(cos_sim(np.array([1.0, 2.0]), np.array([-1.0, -2.0])))   # opposite: about -1


# %% 4. Matrix multiplication and the shape rule
A = np.arange(6).reshape(2, 3)
B = np.arange(12).reshape(3, 4)
# TODO: print A.shape, B.shape, (A @ B).shape   (expected (2, 3) (3, 4) (2, 4))
# TODO: print A @ B   (expected [[20 23 26 29] [56 68 80 92]])
# TODO: try B @ A and read the error message, then comment the line out
print(A.shape, B.shape, (A @ B).shape)
print(A @ B)
#print(B @ A)

# A neural network layer: 32 images, 784 pixels each, 128 outputs
X = np.ones((32, 784))
W = np.ones((784, 128))
# TODO: predict the shape of X @ W first, then print it
print((X @ W).shape)

# %% 5. A matrix is a transformation
P = np.array([[0, 0], [1, 0], [1, 1], [0, 1], [0, 0]], dtype=float)  # unit square, one point per row
R = np.array([[0, -1],
              [1,  0]])            # rotate 90 degrees counterclockwise
S = np.array([[2, 0],
              [0, 0.5]])           # scale x by 2, y by 0.5
H = np.array([[1, 1],
              [0, 1]])             # shear
# TODO: print R @ np.array([1, 0]) and R @ np.array([0, 1])   (expected [0 1] and [-1 0])
# TODO: 1 x 3 subplots; in each, plot P (gray "o--", label "before")
#       and P @ M.T (blue "o-", label "after") for M in R, S, H
#       ax.set_aspect("equal"), ax.grid(True), ax.legend()
print(R @ np.array([1, 0]))
print(R @ np.array([0, 1]))
fig, axes = plt.subplots(1, 3, figsize=(12, 4))
for ax, M, title in zip(axes, [R, S, H], ["rotate 90 degrees", "scale", "shear"]):
    Q = P @ M.T
    ax.plot(P[:, 0], P[:, 1], "o--", color="gray", label="before")
    ax.plot(Q[:, 0], Q[:, 1], "o-", color="tab:blue", label="after")
    ax.set_title(title)
    ax.set_aspect("equal")
    ax.grid(True)
    ax.legend()
plt.tight_layout()
plt.show()

# %% 6. Transpose and inverse
M = np.array([[2, 1],
              [1, 1]])
# TODO: print A.T and A.T.shape   (expected shape (3, 2))
# TODO: Mi = np.linalg.inv(M), print Mi   (expected [[ 1. -1.] [-1.  2.]])
# TODO: print M @ Mi and np.allclose(M @ Mi, np.eye(2))   (identity, True)
print(A.T, A.T.shape)
Mi = np.linalg.inv(M)
print(Mi)
print(M @ Mi)
print(np.allclose(M @ Mi, np.eye(2)))
pt = np.array([3, 2])
# TODO: moved = M @ pt  (expected [8 5]), then undo it with Mi @ moved (expected [3. 2.])
# TODO: try np.linalg.inv(np.array([[1, 2], [2, 4]])) and read the error, then comment it out
moved = M @ pt
print(moved)
#np.linalg.inv(np.array([[1, 2], [2, 4]]))

# %% 7. Main exercise: which things are similar?
names = ["cat", "dog", "tiger", "car", "truck"]
# features:  furry  pet  wild  wheels
V = np.array([
    [0.9, 1.0, 0.2, 0.0],   # cat
    [0.8, 0.9, 0.1, 0.0],   # dog
    [0.9, 0.1, 1.0, 0.0],   # tiger
    [0.0, 0.1, 0.0, 1.0],   # car
    [0.0, 0.0, 0.1, 0.9],   # truck
])
# (a) TODO: norms = length of every row, shape (5, 1)   (hint: axis=1, keepdims=True)
# (b) TODO: U = V / norms   (every row now has length 1)
# (c) TODO: Sim = U @ U.T, print Sim.shape (5, 5) and np.round(Sim, 2)
# (d) TODO: check against cos_sim with two for loops: np.allclose(...) should be True
# (e) TODO: most similar pair that is not the same thing
#           T = Sim.copy(); np.fill_diagonal(T, -np.inf)
#           i, j = np.unravel_index(np.argmax(T), T.shape)
#           expected: cat dog 0.998
# (f) TODO: plt.imshow(Sim, vmin=0, vmax=1), colorbar, names on both axes
#           (plt.xticks(range(5), names), plt.yticks(range(5), names)),
#           save as day08_similarity.png before plt.show()
norms = np.linalg.norm(V, axis=1, keepdims=True)
U = V / norms
Sim = U @ U.T
print(Sim.shape)
print(np.round(Sim, 2))
for i in range(len(names)):
    for j in range(len(names)):
        assert np.allclose(Sim[i, j], cos_sim(V[i], V[j]))
T = Sim.copy()
np.fill_diagonal(T, -np.inf)
i, j = np.unravel_index(np.argmax(T), T.shape)
print(names[i], names[j], Sim[i, j])
plt.imshow(Sim, vmin=0, vmax=1)
plt.colorbar()
plt.xticks(range(5), names)
plt.yticks(range(5), names)
plt.savefig("day08_similarity.png")
plt.show()  
# %%
