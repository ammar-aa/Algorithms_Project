#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10000

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        fprintf(stderr, "Usage: reader.exe <input_file>\n");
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

    if (weights == NULL)
    {
        fprintf(stderr, "Error: Memory allocation failed.\n");
        fclose(file);
        return 1;
    }

    long long total_weight = 0;

    for (int i = 0; i < n; i++)
    {
        if (fscanf(file, "%d", &weights[i]) != 1)
        {
            fprintf(stderr, "Error: Invalid weight at item %d.\n", i + 1);
            free(weights);
            fclose(file);
            return 1;
        }

        if (weights[i] <= 0 || weights[i] > capacity)
        {
            fprintf(stderr, "Error: Invalid weight at item %d.\n", i + 1);
            free(weights);
            fclose(file);
            return 1;
        }

        total_weight += weights[i];
    }

    fclose(file);

    printf("Bin Packing Reader Results\n");
    printf("--------------------------\n");

    printf("Number of items: %d\n", n);
    printf("Bin capacity: %d\n", capacity);
    printf("Total weight: %lld\n", total_weight);

    printf("ITEMS_READ=%d\n", n);
    printf("CAPACITY=%d\n", capacity);
    printf("TOTAL_WEIGHT=%lld\n", total_weight);

    free(weights);

    return 0;
}