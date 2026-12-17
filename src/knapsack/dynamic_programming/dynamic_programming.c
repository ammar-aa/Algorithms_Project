#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <limits.h>
#include <windows.h>

#define MAX_ITEMS 100000
#define MAX_CAPACITY 10000000

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr,
                "Usage: dynamic_programming.exe <input_file>\n");
        return 1;
    }

    FILE *file = fopen(argv[1], "r");

    if (file == NULL)
    {
        fprintf(stderr, "Error: Could not open file.\n");
        return 1;
    }

    int n, capacity;

    if (fscanf(file, "%d %d", &n, &capacity) != 2)
    {
        fprintf(stderr, "Error: Invalid input header.\n");
        fclose(file);
        return 1;
    }

    if (n <= 0 || n > MAX_ITEMS ||
        capacity <= 0 || capacity > MAX_CAPACITY)
    {
        fprintf(stderr, "Error: Invalid problem dimensions.\n");
        fclose(file);
        return 1;
    }

    int *weights = malloc((size_t)n * sizeof(int));
    int *values = malloc((size_t)n * sizeof(int));

    if (weights == NULL || values == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        free(weights);
        free(values);
        fclose(file);
        return 1;
    }

    // Read items: profit first, weight second
    for (int i = 0; i < n; i++)
    {
        if (fscanf(file, "%d %d",
                   &values[i], &weights[i]) != 2)
        {
            fprintf(stderr, "Error: Invalid item data.\n");

            free(weights);
            free(values);
            fclose(file);

            return 1;
        }

        if (weights[i] <= 0 || values[i] < 0)
        {
            fprintf(stderr, "Error: Invalid item.\n");

            free(weights);
            free(values);
            fclose(file);

            return 1;
        }
    }

    fclose(file);

    // Allocate DP array
    size_t dp_size = (size_t)capacity + 1;

    int64_t *dp = calloc(dp_size, sizeof(int64_t));

    if (dp == NULL)
    {
        fprintf(stderr, "Error: DP memory allocation failed.\n");

        free(weights);
        free(values);

        return 1;
    }

    // Start measuring algorithm runtime
    LARGE_INTEGER frequency;
    LARGE_INTEGER start_time;
    LARGE_INTEGER end_time;

    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start_time);

    // Dynamic Programming
    for (int i = 0; i < n; i++)
    {
        if (weights[i] > capacity)
            continue;

        for (int w = capacity; w >= weights[i]; w--)
        {
            int64_t previous_value = dp[w - weights[i]];

            if (previous_value > INT64_MAX - values[i])
            {
                fprintf(stderr, "Error: Value overflow.\n");

                free(weights);
                free(values);
                free(dp);

                return 1;
            }

            int64_t new_value =
                previous_value + values[i];

            if (new_value > dp[w])
            {
                dp[w] = new_value;
            }
        }
    }

    QueryPerformanceCounter(&end_time);

    // Calculate runtime in milliseconds
    double runtime_ms =
        (double)(end_time.QuadPart - start_time.QuadPart)
        * 1000.0 / (double)frequency.QuadPart;

    int64_t best_value = dp[capacity];

    // Output results
    printf("Dynamic Programming Results\n");
    printf("----------------------------\n");

    printf("Number of items: %d\n", n);
    printf("Capacity: %d\n", capacity);
    printf("Best value: %lld\n", (long long)best_value);

    printf("BEST_VALUE=%lld\n", (long long)best_value);
    printf("RUNTIME_MS=%.6f\n", runtime_ms);

    free(weights);
    free(values);
    free(dp);

    return 0;
}