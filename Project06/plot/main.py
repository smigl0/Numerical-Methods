from pathlib import Path
from cycler import cycler
import matplotlib.pyplot as plt
import numpy as np

cmap = plt.get_cmap("viridis")
plt.rcParams["axes.prop_cycle"] = cycler(color=cmap(np.linspace(0.2, 0.8, 4)))

def read_list(path):
    text = Path(path).read_text().strip().rstrip(",")
    return [float(val) for val in text.split(",") if val.strip()]


def eval_poly(x, coeffs):
    total = np.zeros_like(x)
    for power, c in enumerate(coeffs):
        total = total + c * (x**power)
    return total


c6 = read_list("../data/coefficients/coefficients6.txt")
c10 = read_list("../data/coefficients/coefficients10.txt")
c20 = read_list("../data/coefficients/coefficients20.txt")

y8 = read_list("../data/points8.csv")
y30 = read_list("../data/points30.csv")

x = np.linspace(0, 3 * np.pi, 200)
x8 = np.linspace(0, 3 * np.pi, len(y8))
x30 = np.linspace(0, 3 * np.pi, len(y30))

p6 = eval_poly(x, c6)
p10 = eval_poly(x, c10)
p20 = eval_poly(x, c20)

out = Path(".")
out.mkdir(parents=True, exist_ok=True)

# 1. Poly 6
fig, ax = plt.subplots()
ax.plot(x, p6, label="K=6")
ax.scatter(x8, y8, label="N=8")
ax.legend()
fig.savefig(out / "poly6.png", dpi=300)
plt.close(fig)

# 2. Poly 10
fig, ax = plt.subplots()
ax.plot(x, p10, label="K=10")
ax.scatter(x30, y30, label="N=30")
ax.legend()
fig.savefig(out / "poly10.png", dpi=300)
plt.close(fig)

# 3. Poly 20
fig, ax = plt.subplots()
ax.plot(x, p20, label="K=20")
ax.scatter(x30, y30, label="N=30")
ax.legend()
fig.savefig(out / "poly20.png", dpi=300)
plt.close(fig)

# 4. All together
fig, ax = plt.subplots()
ax.plot(x, p6, label="K=6")
ax.plot(x, p10, label="K=10")
ax.plot(x, p20, label="K=20")
ax.scatter(x8, y8, label="N=8")
ax.legend()
fig.savefig(out / "all.png", dpi=300)
plt.close(fig)
