import csv
import matplotlib.pyplot as plt

with open("complete_benchmark_results.csv", newline="", encoding="utf-8") as file:
    rows = list(csv.DictReader(file))

sizes = [int(r["dataset_size"]) for r in rows]

def plot(keys, labels, title, ylabel, filename, logarithmic=False):
    plt.figure(figsize=(9, 5.5))
    for key, label in zip(keys, labels):
        values = [float(r[key]) for r in rows]
        plt.plot(sizes, values, marker="o", linewidth=2, label=label)
    if logarithmic:
        plt.yscale("log")
    plt.xlabel("Dataset Size (records)")
    plt.ylabel(ylabel)
    plt.title(title)
    plt.grid(True, which="both", linestyle="--", alpha=0.5)
    plt.legend()
    plt.tight_layout()
    plt.savefig(filename, dpi=200)
    plt.show()

plot(
    ["linked_list_detection_ms", "bst_detection_ms", "avl_detection_ms"],
    ["Linked List", "BST", "AVL Tree"],
    "Duplicate Detection Time Comparison",
    "Detection Time (ms; logarithmic scale)",
    "duplicate_detection_comparison.png",
    True
)

plot(
    ["original_linked_list_load_ms", "original_bst_insertion_ms", "original_avl_insertion_ms"],
    ["Linked List load", "BST insertion", "AVL insertion"],
    "Original Dataset: Structure Construction Time",
    "Time (ms)",
    "original_dataset_construction.png"
)

plot(
    ["second_linked_list_load_ms", "second_bst_insertion_ms", "second_avl_insertion_ms"],
    ["Linked List load", "BST insertion", "AVL insertion"],
    "Second Dataset: Structure Construction Time",
    "Time (ms)",
    "second_dataset_construction.png"
)
