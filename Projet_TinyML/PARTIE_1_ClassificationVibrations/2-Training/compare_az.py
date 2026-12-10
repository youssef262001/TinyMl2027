import pandas as pd
import matplotlib.pyplot as plt
import glob
import os

classes = ["stationary", "phone", "coffee_machine", "shaver"]

data = {}

for label in classes:
    df = pd.read_csv(f"dataset/{label}.csv")
    data[label] = df["az"].head(1000)

# Même échelle verticale pour les quatre graphiques
y_min = min(values.min() for values in data.values())
y_max = max(values.max() for values in data.values())

fig, axes = plt.subplots(4, 1, figsize=(13, 10), sharex=True)

for ax, label in zip(axes, classes):
    ax.plot(data[label].values)
    ax.set_title(label)
    ax.set_ylabel("az (g)")
    ax.set_ylim(y_min, y_max)
    ax.grid(True)

axes[-1].set_xlabel("Numéro de mesure")

plt.tight_layout()
plt.savefig("comparison_az.png", dpi=150)
plt.show()
