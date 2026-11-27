// Block averaging with OpenMP.
// Reads 100000 numbers and replaces every block of 100 numbers by its average,
// so 100000 numbers become 1000 numbers (a simple smoothing filter).
// The program runs a serial version and an OpenMP version, then compares
// the time and checks that both give the same result.
//
// Usage: block_average [input_file] [output_file] [threads]

#define _CRT_SECURE_NO_WARNINGS   // only needed for Visual Studio
#include <stdio.h>
#include <stdlib.h>
#include <omp.h>

#define N 100000            // how many numbers are in the input file
#define BLOCK 100           // how many numbers go into one average
#define M (N / BLOCK)       // how many averages we get (1000)
#define REPEATS 1000        // one run takes microseconds, so we repeat it to get a stable time

double arr[N];
double serial_result[M];
double parallel_result[M];

// sum of one block of numbers
double block_sum(const double ar[], int block) {
    double result = 0;
    for (int j = block * BLOCK; j < block * BLOCK + BLOCK; j++) {
        result = result + ar[j];
    }
    return result;
}

void average_serial(void) {
    for (int b = 0; b < M; b++) {
        serial_result[b] = block_sum(arr, b) / BLOCK;
    }
}

// each thread takes some blocks, so no two threads write to the same place
void average_parallel(void) {
#pragma omp parallel for
    for (int b = 0; b < M; b++) {
        parallel_result[b] = block_sum(arr, b) / BLOCK;
    }
}

int main(int argc, char *argv[])
{
    const char *input_path = (argc > 1) ? argv[1] : "data/input.txt";
    const char *output_path = (argc > 2) ? argv[2] : "output.txt";
    int number_of_threads = (argc > 3) ? atoi(argv[3]) : omp_get_max_threads();
    omp_set_num_threads(number_of_threads);

    // read the numbers
    FILE *f = fopen(input_path, "r");
    if (f == NULL) {
        printf("The file %s could not be opened\n", input_path);
        return 1;
    }
    for (int i = 0; i < N; i++) {
        if (fscanf(f, "%lf", &arr[i]) != 1) {
            printf("The file must contain %d numbers (stopped at number %d)\n", N, i);
            fclose(f);
            return 1;
        }
    }
    fclose(f);

    // time the serial version
    double t = omp_get_wtime();
    for (int r = 0; r < REPEATS; r++) {
        average_serial();
    }
    double serial_time = (omp_get_wtime() - t) / REPEATS;

    // time the parallel version
    t = omp_get_wtime();
    for (int r = 0; r < REPEATS; r++) {
        average_parallel();
    }
    double parallel_time = (omp_get_wtime() - t) / REPEATS;

    // check that both versions give the same numbers
    int same = 1;
    for (int b = 0; b < M; b++) {
        if (serial_result[b] != parallel_result[b]) {
            same = 0;
        }
    }

    printf("threads:        %d\n", number_of_threads);
    printf("serial time:    %f ms (average of %d runs)\n", serial_time * 1000, REPEATS);
    printf("parallel time:  %f ms (average of %d runs)\n", parallel_time * 1000, REPEATS);
    printf("speedup:        %.2fx\n", serial_time / parallel_time);
    printf("same result:    %s\n", same ? "yes" : "NO");

    // write the 1000 averages
    FILE *p = fopen(output_path, "w");
    if (p == NULL) {
        printf("The file %s could not be written\n", output_path);
        return 1;
    }
    for (int b = 0; b < M; b++) {
        fprintf(p, "%f ", parallel_result[b]);
    }
    fclose(p);
    return 0;
}
