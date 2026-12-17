# Experimental Results

This page summarizes the checked-in CSV result files. The full research discussion and methodology are available in [`Knapsack_BinPacking_Final_Paper.pdf`](Knapsack_BinPacking_Final_Paper.pdf).

## Execution outcomes

| Problem | Planned runs | Successful | Timeouts | Errors / other failures |
|---|---:|---:|---:|---:|
| 0–1 Knapsack | 450 | 400 | 50 | 0 |
| Bin Packing | 300 | 300 | 0 | 0 |
| **Total** | **750** | **700** | **50** | **0** |

All 50 timeouts occurred in Knapsack Branch and Bound. The other algorithms completed all their measured runs.

## Solution quality

Optimality is counted per selected instance, rather than per repeated execution.

| Problem | Algorithm | Completed instances | Optimal instances |
|---|---|---:|---:|
| Knapsack | Dynamic Programming | 30/30 | 30/30 |
| Knapsack | Branch and Bound | 20/30 | 20/20 completed |
| Knapsack | Greedy 1/2 Approximation | 30/30 | 3/30 |
| Bin Packing | First Fit | 30/30 | 4/30 |
| Bin Packing | First Fit Decreasing | 30/30 | 4/30 |

For Branch and Bound, the ten incomplete instances are:

- `knapPI_1_10000_1000_1`
- `knapPI_1_5000_1000_1`
- `knapPI_2_10000_1000_1`
- `knapPI_2_2000_1000_1`
- `knapPI_2_5000_1000_1`
- `knapPI_3_10000_1000_1`
- `knapPI_3_1000_1000_1`
- `knapPI_3_2000_1000_1`
- `knapPI_3_5000_1000_1`
- `knapPI_3_500_1000_1`

Each of these instances timed out in all five measured repetitions.

## Bin Packing comparison

FF and FFD returned identical bin counts on all 30 selected instances. Each method reached the reference optimum on four instances. Across the selected sample, each method had a total absolute gap of 112 bins, corresponding to an average gap of approximately 3.73 bins per instance.

This equality is specific to the selected inputs and the current implementations. It does not establish that FF and FFD are equivalent in general.

## Interpreting the gaps

The experiment uses different objective directions:

- **Knapsack is a maximization problem:** `gap = reference optimum − returned profit`.
- **Bin Packing is a minimization problem:** `gap = returned bin count − reference optimum`.

A gap of zero indicates that the returned objective matches the known optimum. A positive gap indicates a feasible result that is not optimal.

A timeout is not a solution and is not treated as an objective gap.

## Result files

The complete records are available here:

- [`results/knapsack/raw_results.csv`](../results/knapsack/raw_results.csv)
- [`results/knapsack/summary.csv`](../results/knapsack/summary.csv)
- [`results/bin_packing/raw_results.csv`](../results/bin_packing/raw_results.csv)
- [`results/bin_packing/summary.csv`](../results/bin_packing/summary.csv)

These results are empirical observations from the 60 selected instances and should not be read as universal performance rankings.
