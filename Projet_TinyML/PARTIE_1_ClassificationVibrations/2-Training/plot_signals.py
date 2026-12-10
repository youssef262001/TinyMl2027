import pandas as pd
import matplotlib.pyplot as plt

classes = [
    "stationary",
    "phone",
    "coffee_machine",
    "shaver"
]

fig, axes = plt.subplots(4, 1, figsize=(14, 12))

for ax, label in zip(axes, classes):
    df = pd.read_csv(f"dataset/{label}.csv")

    # Afficher les 500 premières mesures
    df = df.head(500)

    ax.plot(df["timestamp_ms"], df["ax"], label="ax")
    ax.plot(df["timestamp_ms"], df["ay"], label="ay")
    ax.plot(df["timestamp_ms"], df["az"], label="az")

    ax.set_title(label)
    ax.set_ylabel("Accélération (g)")
    ax.legend()
    ax.grid(True)

axes[-1].set_xlabel("Temps (ms)")

plt.tight_layout()
plt.savefig("comparison_signals.png", dpi=150)
plt.show()
