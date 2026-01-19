import pandas as pd
import matplotlib.pyplot as plt
import seaborn as sns
from pathlib import Path

sns.set(style="whitegrid")

OUTPUT_DIR = Path("output/plots")
EXPERIMENTS_DIR = Path("output/experiments")
OUTPUT_DIR.mkdir(parents=True, exist_ok=True)

def plot_quantum_sweep(csv_file: Path):
    df = pd.read_csv(csv_file)
    df["value"] = df["parameter"].apply(lambda x: x if str(x).isdigit() else x)
    df["value"] = pd.to_numeric(df["value"], errors="coerce")

    metrics = ["throughput", "avg_turn", "avg_wait"]
    for m in metrics:
        plt.figure(figsize=(6,4))
        sns.lineplot(data=df, x="value", y=m, marker="o")
        plt.title(f"RR Quantum Sweep - {m}")
        plt.xlabel("Quantum")
        plt.ylabel(m)
        plt.tight_layout()
        outfile = OUTPUT_DIR / f"quantum_sweep_{m}.png"
        plt.savefig(outfile)
        plt.close()
        print(f"Saved {outfile}")

def plot_process_count_sweep(csv_file: Path):
    df = pd.read_csv(csv_file)

    metrics = ["throughput", "avg_turn", "avg_wait", "cpu_util"]
    for m in metrics:
        plt.figure(figsize=(7,5))
        sns.lineplot(data=df, x="value", y=m, hue="policy", marker="o")
        plt.title(f"Process Count Sweep - {m}")
        plt.xlabel("Process Count")
        plt.ylabel(m)
        plt.legend(title="Policy", bbox_to_anchor=(1.05, 1), loc="upper left")
        plt.tight_layout()
        outfile = OUTPUT_DIR / f"proc_count_sweep_{m}.png"
        plt.savefig(outfile)
        plt.close()
        print(f"Saved {outfile}")

def main():
    qfile = EXPERIMENTS_DIR / "quantum_sweep.csv"
    if qfile.exists():
        plot_quantum_sweep(qfile)
    else:
        print("No quantum_sweep.csv found.")

    pfile = EXPERIMENTS_DIR / "process_count_sweep.csv"
    if pfile.exists():
        plot_process_count_sweep(pfile)
    else:
        print("No process_count_sweep.csv found.")

if __name__ == "__main__":
    main()
