import matplotlib.pyplot as plt
import csv
import os

csv_path = os.path.join(os.path.dirname(__file__), "..", "results", "tables", "bench.csv")
plot_path = os.path.join(os.path.dirname(__file__), "..", "results", "plots", "benchmark.png")

Ns = []
bst_insert = []
bst_search = []
arr_insert = []
arr_search = []

with open(csv_path, "r") as f:
    reader = csv.DictReader(f)
    for row in reader:
        Ns.append(int(row["N"]))
        bst_insert.append(float(row["BST_Insert"]))
        bst_search.append(float(row["BST_Search"]))
        arr_insert.append(float(row["Array_Insert"]))
        arr_search.append(float(row["Array_Search"]))

fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(14, 6))

ax1.plot(Ns, bst_insert, marker="o", label="BST Insert (O(log n))", color="blue")
ax1.plot(Ns, arr_insert, marker="s", label="Array Insert (O(n))", color="red")
ax1.set_xscale("log")
ax1.set_yscale("log")
ax1.set_xlabel("Number of elements (N)")
ax1.set_ylabel("Time (ms)")
ax1.set_title("Insertion Time")
ax1.grid(True, which="both", ls="--")
ax1.legend()

ax2.plot(Ns, bst_search, marker="o", label="BST Search (O(log n))", color="blue")
ax2.plot(Ns, arr_search, marker="s", label="Array Search (O(log n))", color="red")
ax2.set_xscale("log")
ax2.set_yscale("log")
ax2.set_xlabel("Number of elements (N)")
ax2.set_ylabel("Time (ms)")
ax2.set_title("Search Time")
ax2.grid(True, which="both", ls="--")
ax2.legend()

plt.tight_layout()
os.makedirs(os.path.dirname(plot_path), exist_ok=True)
plt.savefig(plot_path, dpi=120)
print(f"Plot saved to {plot_path}")