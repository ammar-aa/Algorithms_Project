#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <float.h>
#include <math.h>
#include <windows.h>

#define MAX_ITEMS 100000

typedef struct
{
    int weight;
    int value;
    long double ratio;
} Item;

typedef struct
{
    int level;
    int weight;
    int64_t value;
    long double bound;
} Node;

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

// Calculate upper bound using fractional knapsack
long double calculate_bound(
    Node node,
    int n,
    int capacity,
    Item items[])
{
    if (node.weight >= capacity)
        return (long double)node.value;

    long double bound = (long double)node.value;

    int total_weight = node.weight;
    int j = node.level + 1;

    while (j < n &&
           items[j].weight <= capacity - total_weight)
    {
        total_weight += items[j].weight;
        bound += items[j].value;
        j++;
    }

    if (j < n)
    {
        int remaining = capacity - total_weight;

        bound += (long double)remaining * items[j].ratio;
    }

    return bound;
}

// Check whether a node can be safely pruned
int cannot_improve(long double bound, int64_t best_value)
{
    long double tolerance =
        8.0L * LDBL_EPSILON * (fabsl(bound) + 1.0L);

    return bound + tolerance <= (long double)best_value;
}

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr,
                "Usage: branch_and_bound.exe <input_file>\n");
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

    // Allocate DFS stack
    size_t stack_capacity = (size_t)2 * n + 2;

    Node *stack = malloc(stack_capacity * sizeof(Node));

    if (stack == NULL)
    {
        fprintf(stderr, "Error: Stack allocation failed.\n");
        free(items);
        return 1;
    }

    // Timer setup
    LARGE_INTEGER frequency;
    LARGE_INTEGER start_time;
    LARGE_INTEGER end_time;

    QueryPerformanceFrequency(&frequency);

    // Start measuring algorithm runtime
    QueryPerformanceCounter(&start_time);

    // Sort items by value-to-weight ratio
    qsort(items, n, sizeof(Item), compare_items);

    size_t top = 0;
    int64_t best_value = 0;

    Node root = {
        .level = -1,
        .weight = 0,
        .value = 0,
        .bound = 0
    };

    root.bound = calculate_bound(root, n, capacity, items);

    stack[top++] = root;

    // Branch and Bound using DFS
    while (top > 0)
    {
        Node current = stack[--top];

        if (cannot_improve(current.bound, best_value))
            continue;

        int next_level = current.level + 1;

        if (next_level >= n)
            continue;

        // Branch 1: Include the next item
        if (items[next_level].weight <=
            capacity - current.weight)
        {
            Node include = current;

            include.level = next_level;
            include.weight += items[next_level].weight;
            include.value += items[next_level].value;

            if (include.value > best_value)
                best_value = include.value;

            include.bound = calculate_bound(
                include, n, capacity, items);

            if (!cannot_improve(include.bound, best_value))
            {
                if (top >= stack_capacity)
                {
                    fprintf(stderr, "Error: DFS stack overflow.\n");

                    free(stack);
                    free(items);
                    return 1;
                }

                stack[top++] = include;
            }
        }

        // Branch 2: Exclude the next item
        Node exclude = current;

        exclude.level = next_level;

        exclude.bound = calculate_bound(
            exclude, n, capacity, items);

        if (!cannot_improve(exclude.bound, best_value))
        {
            if (top >= stack_capacity)
            {
                fprintf(stderr, "Error: DFS stack overflow.\n");

                free(stack);
                free(items);
                return 1;
            }

            stack[top++] = exclude;
        }
    }

    // Stop measuring algorithm runtime
    QueryPerformanceCounter(&end_time);

    double runtime_ms =
        (double)(end_time.QuadPart - start_time.QuadPart)
        * 1000.0 / (double)frequency.QuadPart;

    // Output results
    printf("Branch and Bound Results\n");
    printf("------------------------\n");

    printf("Number of items: %d\n", n);
    printf("Capacity: %d\n", capacity);
    printf("Best value: %lld\n", (long long)best_value);

    printf("BEST_VALUE=%lld\n", (long long)best_value);
    printf("RUNTIME_MS=%.6f\n", runtime_ms);

    free(stack);
    free(items);

    return 0;
}