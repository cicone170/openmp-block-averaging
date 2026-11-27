# Draws the input numbers and their block averages.
# Needs: pip install matplotlib
# Run it from the project folder: python docs/make_plot.py
import matplotlib.pyplot as plt

data = [float(x) for x in open("data/input.txt").read().split()]
avg = [float(x) for x in open("data/expected_output.txt").read().split()]
block = 100

fig, (top, bottom) = plt.subplots(2, 1, figsize=(10, 7))

# top: everything
centers = [i * block + block / 2 for i in range(len(avg))]
top.plot(data, color="lightgray", linewidth=0.3, label="input (100,000 numbers)")
top.plot(centers, avg, color="tab:orange", linewidth=1.2, label="block averages (1,000 numbers)")
top.set_title("All the data")
top.legend(loc="upper right")

# bottom: zoom on the first 20 blocks, one flat line per block
show = 20
bottom.plot(range(show * block), data[:show * block], color="lightgray", linewidth=0.8, label="input")
for i in range(show):
    bottom.hlines(avg[i], i * block, (i + 1) * block, color="tab:orange", linewidth=2.5,
                  label="average of each block of 100" if i == 0 else None)
bottom.set_title("Zoom on the first 20 blocks")
bottom.set_xlabel("position in the input")
bottom.legend(loc="upper right")

plt.tight_layout()
plt.savefig("docs/plot.png", dpi=130)
