# Experimental Protocol

The experiment harness is `src/python_backend/run_experiments.py`. It locates benchmark instances relative to the script, validates the expected counts and reference solutions, runs the C executables, and writes CSV outputs.

## Configuration

The current script defines:

| Setting | Value |
|---|---:|
| Knapsack instances | 30 |
| Bin Packing instances | 30 |
| Warm-up runs per instance–algorithm pair | 1 |
| Measured repetitions | 5 |
| Process timeout | 10 seconds |

The total planned measured executions are:

- Knapsack: `30 instances × 3 algorithms × 5 repetitions = 450`
- Bin Packing: `30 instances × 2 algorithms × 5 repetitions = 300`
- **Total: 750 measured executions**

Warm-up runs are additional and are not written as measured rows in the raw CSV files.

## Execution flow

1. Discover the Knapsack and Bin Packing input files.
2. Verify the expected count for each problem.
3. Verify that every selected instance has a reference optimum.
4. Verify that the expected executable files exist.
5. Run one warm-up for each instance–algorithm pair.
6. Run five measured repetitions for each pair.
7. Capture the process output and parse the objective and internal runtime fields.
8. Record the status and calculate the objective gap.
9. Write raw results and per-instance summaries.

Run from the repository root:

```bat
python src\python_backend\run_experiments.py
```

The script expects these executables to exist at their corresponding source folders:

- `src/knapsack/dynamic_programming/dynamic_programming.exe`
- `src/knapsack/branch_and_bound/branch_and_bound.exe`
- `src/knapsack/greedy/greedy.exe`
- `src/bin_packing/first_fit/first_fit.exe`
- `src/bin_packing/first_fit_decreasing/first_fit_decreasing.exe`

## Timing

Each C implementation measures its algorithmic region using `QueryPerformanceCounter` / `QueryPerformanceFrequency`. Parsing and file input happen before the timer starts.

The timing boundary is algorithm-specific:

- B&B includes item sorting and search.
- FFD includes sorting and packing.
- FF measures the packing loop.

The Python timeout is a process-level safeguard. A timed-out process has no valid internal runtime value and is recorded with status `TIMEOUT`.

## Raw result schema

The raw CSV files contain:

| Column | Meaning |
|---|---|
| `problem` | `knapsack` or `bin_packing` |
| `instance` | Input filename |
| `algorithm` | Algorithm identifier |
| `run` | Measured repetition number (1–5) |
| `status` | Execution status, such as `SUCCESS` or `TIMEOUT` |
| `runtime_ms` | Runtime reported by the C program, in milliseconds |
| `objective` | Returned profit or number of bins |
| `reference` | Known optimum for the instance |
| `gap` | Difference from the reference optimum |

## Summary result schema

The summary CSV files group successful measured rows by instance and algorithm.

| Column | Meaning |
|---|---|
| `instance` | Input filename |
| `algorithm` | Algorithm identifier |
| `successful_runs` | Number of successful measured runs in the group |
| `median_runtime_ms` | Median of successful run times |
| `iqr_runtime_ms` | Interquartile range calculated by the script |
| `objective` | Objective value from the successful group |
| `gap` | Objective gap from the reference |

The summary generator excludes unsuccessful runs from runtime and objective summaries.
