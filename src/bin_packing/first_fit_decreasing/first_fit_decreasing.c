#include <stdio.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_ITEMS 10000

int compare_descending(const void *a, const void *b)
{
    int x = *(const int *)a;
    int y = *(const int *)b;

    if (x < y)
        return 1;

    if (x > y)
        return -1;

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr,
                "Usage: first_fit_decreasing.exe <input_file>\n");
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

    if (n <= 0 || n > MAX_ITEMS || capacity <= 0)
    {
        fprintf(stderr, "Error: Invalid problem dimensions.\n");
        fclose(file);
        return 1;
    }

    int *weights = malloc((size_t)n * sizeof(int));
    int *remaining = malloc((size_t)n * sizeof(int));

    if (weights == NULL || remaining == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        free(weights);
        free(remaining);
        fclose(file);
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        if (fscanf(file, "%d", &weights[i]) != 1 ||
            weights[i] <= 0 || weights[i] > capacity)
        {
            fprintf(stderr,
                    "Error: Invalid weight at item %d.\n", i + 1);

            free(weights);
            free(remaining);
            fclose(file);
            return 1;
        }
    }

    fclose(file);

    LARGE_INTEGER frequency, start, end;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start);

    // Sort items in descending order
    qsort(weights, (size_t)n, sizeof(int), compare_descending);

    // First Fit Decreasing algorithm
    int bin_count = 0;

    for (int i = 0; i < n; i++)
    {
        int placed = 0;

        for (int j = 0; j < bin_count; j++)
        {
            if (remaining[j] >= weights[i])
            {
                remaining[j] -= weights[i];
                placed = 1;
                break;
            }
        }

        if (!placed)
        {
            remaining[bin_count] = capacity - weights[i];
            bin_count++;
        }
    }

    QueryPerformanceCounter(&end);

    double runtime_ms =
        (double)(end.QuadPart - start.QuadPart) * 1000.0 /
        frequency.QuadPart;

    printf("First Fit Decreasing Results\n");
    printf("----------------------------\n");
    printf("Number of items: %d\n", n);
    printf("Bin capacity: %d\n", capacity);
    printf("Bins used: %d\n", bin_count);

    printf("BINS_USED=%d\n", bin_count);
    printf("RUNTIME_MS=%.6f\n", runtime_ms);

    free(weights);
    free(remaining);

    return 0;
}