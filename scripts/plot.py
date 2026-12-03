import pandas as pd
import matplotlib.pyplot as plt

# График 1: BST против массива
b = pd.read_csv("results/tables/bench.csv")
fig, ax = plt.subplots(1, 2, figsize=(11, 4))
ax[0].plot(b["N"], b["BST_Insert"], "o-", label="BST")
ax[0].plot(b["N"], b["Array_Insert"], "s-", label="Sorted array")
ax[0].set(title="Вставка", xlabel="N", ylabel="мкс", xscale="log", yscale="log")
ax[1].plot(b["N"], b["BST_Search"], "o-", label="BST")
ax[1].plot(b["N"], b["Array_Search"], "s-", label="Sorted array")
ax[1].set(title="Поиск", xlabel="N", ylabel="мкс", xscale="log", yscale="log")
for a in ax:
    a.legend(); a.grid(True, which="both", alpha=0.3)
plt.tight_layout()
plt.savefig("results/plots/bst_vs_array.png", dpi=150)

# График 2: с индексом и без индекса
i = pd.read_csv("results/tables/index_vs_scan.csv")
plt.figure(figsize=(6, 4))
plt.plot(i["N"], i["Naive_per_query_us"], "o-", label="Без индекса")
plt.plot(i["N"], i["Index_per_query_us"], "s-", label="С индексом")
plt.xscale("log"); plt.yscale("log")
plt.xlabel("N (слов в тексте)"); plt.ylabel("мкс на запрос")
plt.title("Поиск: с индексом и без"); plt.legend(); plt.grid(True, which="both", alpha=0.3)
plt.tight_layout()
plt.savefig("results/plots/index_vs_scan.png", dpi=150)