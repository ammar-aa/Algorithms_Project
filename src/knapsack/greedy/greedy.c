#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <windows.h>

#define MAX_ITEMS 100000

typedef struct
{
    int weight;
    int value;
    long double ratio;
} Item;

int compare_items(const void *a, const void *b)
{
    const Item *x = (const Item *)a;
    const Item *y = (const Item *)b;

    if (x->ratio < y->ratio)
        return 1;

    if (x->ratio > y->ratio)
        return -1;

    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: greedy.exe <input_file>\n");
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

    Item *items = malloc((size_t)n * sizeof(Item));

    if (items == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    // Read items: profit first, weight second
    for (int i = 0; i < n; i++)
    {
        if (fscanf(file, "%d %d",
                   &items[i].value,
                   &items[i].weight) != 2)
        {
            fprintf(stderr, "Error: Invalid item data.\n");

            free(items);
            fclose(file);
            return 1;
        }

        if (items[i].weight <= 0 || items[i].value < 0)
        {
            fprintf(stderr, "Error: Invalid item.\n");

            free(items);
            fclose(file);
            return 1;
        }

        items[i].ratio =
            (long double)items[i].value / items[i].weight;
    }

    fclose(file);

    // Timer setup
    LARGE_INTEGER frequency;
    LARGE_INTEGER start_time;
    LARGE_INTEGER end_time;

    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&start_time);

    // Find the best single item
    int64_t best_single_value = 0;

    for (int i = 0; i < n; i++)
    {
        if (items[i].weight <= capacity &&
            items[i].value > best_single_value)
        {
            best_single_value = items[i].value;
        }
    }

    // Sort by value-to-weight ratio
    qsort(items, n, sizeof(Item), compare_items);

    int total_weight = 0;
    int64_t greedy_value = 0;

    // Greedy selection by ratio
    for (int i = 0; i < n; i++)
    {
        if (items[i].weight <= capacity - total_weight)
        {
            total_weight += items[i].weight;
            greedy_value += items[i].value;
        }
    }

    // Select the better solution
    int64_t best_value;
    int final_weight;

    if (best_single_value > greedy_value)
    {
        best_value = best_single_value;
        final_weight = 0;

        for (int i = 0; i < n; i++)
        {
            if (items[i].value == best_single_value &&
                items[i].weight <= capacity)
            {
                final_weight = items[i].weight;
                break;
            }
        }
    }
    else
    {
        best_value = greedy_value;
        final_weight = total_weight;
    }

    // Stop measuring
    QueryPerformanceCounter(&end_time);

    double runtime_ms =
        (double)(end_time.QuadPart - start_time.QuadPart)
        * 1000.0 / (double)frequency.QuadPart;

    // Output results
    printf("Greedy 1/2 Approximation Results\n");
    printf("--------------------------------\n");

    printf("Number of items: %d\n", n);
    printf("Capacity: %d\n", capacity);
    printf("Total weight: %d\n", final_weight);
    printf("Best value: %lld\n", (long long)best_value);

    printf("BEST_VALUE=%lld\n", (long long)best_value);
    printf("RUNTIME_MS=%.6f\n", runtime_ms);

    free(items);

    return 0;
}