# ⚡ Block Averaging with OpenMP

Smooth a noisy signal using many CPU threads.
**100,000 numbers in, 1,000 averages out.**

![Input and block averages](docs/plot.png)

## 🎯 What it does

The input file has 100,000 numbers.
The program takes every block of 100 numbers and replaces it with its average.
This smooths the noise and makes the signal 100 times smaller.

Each block is independent of the others.
So the blocks can be shared between threads, and every thread works on its own blocks at the same time.

```
[100 numbers] -> average      thread 1
[100 numbers] -> average      thread 2
[100 numbers] -> average      thread 3
...                           (1000 blocks in total)
```

The program runs two versions and compares them:
- a **serial** version (one thread)
- a **parallel** version (OpenMP, `#pragma omp parallel for`)

It prints the time of each one, the speedup, and checks that both give exactly the same numbers.

## 👥 Where it comes from

This started as a project for a Computer Architecture course.
This repo is my cleaned-up version of the code.

## ▶️ How to run

You need a C compiler with OpenMP.

**Linux, or Windows with MinGW:**
```
gcc -O2 -fopenmp src/block_average.c -o block_average
./block_average data/input.txt output.txt 4
```

**Windows with Visual Studio** (open the Developer Command Prompt):
```
cl /O2 /openmp src\block_average.c
block_average.exe data\input.txt output.txt 4
```

The last number is how many threads to use. It is optional.

## ⏱️ Measure the speed on your own computer

Run it with different numbers of threads and compare the speedup:

```
./block_average data/input.txt output.txt 1
./block_average data/input.txt output.txt 2
./block_average data/input.txt output.txt 4
./block_average data/input.txt output.txt 8
```

The speed depends on your CPU, so I don't list numbers here.

## 💡 Notes

- A single run is very short, so timing it once is noisy. That is why the program repeats it 1,000 times and takes the average.
- More threads is not always faster. Starting threads costs time, and this job is small.
- The parallel and the serial version give identical results. The program checks this, and I also compared the output with the file from the original project (`data/expected_output.txt`).
- The course called this a "moving average filter". Strictly, it is a **block average**, because the blocks do not overlap. A real moving average slides by one number at each step and gives about 100,000 outputs.

## 🔧 What I changed from the old version

- replaced the Windows-only functions (`fopen_s`, `fscanf_s`, `printf_s`) with standard C, so it runs anywhere
- removed hard-coded paths like `C:/Users/.../Desktop`. File names are now arguments
- removed a `#pragma omp parallel for` inside the sum function. It did nothing, because OpenMP does not nest by default. And it would have been a bug if nesting was on, since the sum had no `reduction`
- added a serial version, so the speedup can be measured
- repeated the timing 1,000 times
- added checks for a missing file and a file with too few numbers
- added a plot of the input and the averages

## 📁 Files

```
src/block_average.c        The program
data/input.txt             100,000 input numbers
data/expected_output.txt   The 1,000 averages from the original project
docs/plot.png              Plot of the input and the averages
docs/make_plot.py          Python script that draws the plot (needs matplotlib)
```

---

<p align="center">Made by <a href="https://github.com/cicone170">Yacine</a> ⚡</p>
