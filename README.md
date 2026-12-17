# Knapsack and Bin Packing: An Experimental Study

A C-based experimental comparison of classical algorithms for two NP-hard optimization problems:

- **0–1 Knapsack:** Dynamic Programming, Branch and Bound, and a Greedy 1/2-approximation algorithm.
- **One-Dimensional Bin Packing:** First Fit and First Fit Decreasing.

The project combines algorithm implementations, benchmark instances, an experiment runner, raw measurements, per-instance summaries, and the accompanying research paper.

> **Research paper:** [`docs/Knapsack_BinPacking_Final_Paper.pdf`](docs/Knapsack_BinPacking_Final_Paper.pdf)

## Research scope

The evaluation uses 30 selected Knapsack instances and 30 selected Bin Packing instances, each with a known reference optimum. The experiment runner performs one warm-up run and five measured runs for every instance–algorithm pair, with a 10-second process timeout.

### Algorithms

| Problem | Algorithm | Main idea |
|---|---|---|
| 0–1 Knapsack | Dynamic Programming (DP) | Capacity-indexed one-dimensional DP |
| 0–1 Knapsack | Branch and Bound (B&B) | Ratio ordering and fractional-knapsack upper bound |
| 0–1 Knapsack | Greedy 1/2 Approximation | Density-based selection compared with the best single feasible item |
| Bin Packing | First Fit (FF) | Place each item in the first bin with sufficient remaining capacity |
| Bin Packing | First Fit Decreasing (FFD) | Sort items in descending order, then apply First Fit |

## Experimental snapshot

The checked-in result files contain **750 measured executions**:

| Problem | Algorithm | Successful runs | Timeouts | Optimal instances |
|---|---|---:|---:|---:|
| Knapsack | Dynamic Programming | 150/150 | 0 | 30/30 |
| Knapsack | Branch and Bound | 100/150 | 50 | 20/20 completed |
| Knapsack | Greedy 1/2 Approximation | 150/150 | 0 | 3/30 |
| Bin Packing | First Fit | 150/150 | 0 | 4/30 |
| Bin Packing | First Fit Decreasing | 150/150 | 0 | 4/30 |

For Bin Packing, FF and FFD returned the same bin count on all 30 selected instances. These are observations about this benchmark sample and these implementations, not universal equivalence claims.

See [`docs/RESULTS.md`](docs/RESULTS.md) for definitions and interpretation, and the CSV files in `results/` for the underlying records.

## Repository layout

```text
.
├── data/
│   ├── bin_packing/
│   │   ├── Falkenauer_T/
│   │   ├── Falkenauer_U/
│   │   ├── Hard28/
│   │   ├── Scholl/
│   │   └── Solutions.xlsx
│   └── knapsack/
│       └── Pisinger/
│           ├── large_scale/
│           ├── large_scale-optimum/
│           ├── low-dimensional/
│           └── low-dimensional-optimum/
├── docs/
│   ├── Knapsack_BinPacking_Final_Paper.pdf
│   ├── ALGORITHMS.md
│   ├── DATASETS.md
│   ├── EXPERIMENTS.md
│   └── RESULTS.md
├── results/
│   ├── bin_packing/
│   │   ├── raw_results.csv
│   │   └── summary.csv
│   └── knapsack/
│       ├── raw_results.csv
│       └── summary.csv
└── src/
    ├── bin_packing/
    ├── knapsack/
    ├── python_backend/
    │   └── run_experiments.py
    └── reader/
```

## Requirements

The project was developed around a Windows environment and uses:

- Windows (the C programs include `windows.h` and use `QueryPerformanceCounter`).
- GCC with support for C11 (for example, MinGW-w64 GCC).
- Python 3 (standard library only for the experiment runner).

The experiment runner invokes the `.exe` files at their expected paths. Rebuild them from the repository root before running experiments if needed.

## Build

Run these commands from the repository root in **Windows Command Prompt** with GCC available on `PATH`:

```bat
gcc -std=c11 -O2 -Wall -Wextra src\knapsack\dynamic_programming\dynamic_programming.c -o src\knapsack\dynamic_programming\dynamic_programming.exe
gcc -std=c11 -O2 -Wall -Wextra src\knapsack\branch_and_bound\branch_and_bound.c -o src\knapsack\branch_and_bound\branch_and_bound.exe
gcc -std=c11 -O2 -Wall -Wextra src\knapsack\greedy\greedy.c -o src\knapsack\greedy\greedy.exe

gcc -std=c11 -O2 -Wall -Wextra src\bin_packing\first_fit\first_fit.c -o src\bin_packing\first_fit\first_fit.exe
gcc -std=c11 -O2 -Wall -Wextra src\bin_packing\first_fit_decreasing\first_fit_decreasing.c -o src\bin_packing\first_fit_decreasing\first_fit_decreasing.exe

gcc -std=c11 -O2 -Wall -Wextra src\reader\reader.c -o src\reader\reader.exe
```

## Run a single algorithm

Each executable accepts one input-file path. For example:

```bat
src\knapsack\dynamic_programming\dynamic_programming.exe data\knapsack\Pisinger\low-dimensional\f1_l-d_kp_10_269
src\knapsack\branch_and_bound\branch_and_bound.exe data\knapsack\Pisinger\low-dimensional\f1_l-d_kp_10_269
src\knapsack\greedy\greedy.exe data\knapsack\Pisinger\low-dimensional\f1_l-d_kp_10_269

src\bin_packing\first_fit\first_fit.exe data\bin_packing\Falkenauer_U\Falkenauer_u120_00.txt
src\bin_packing\first_fit_decreasing\first_fit_decreasing.exe data\bin_packing\Falkenauer_U\Falkenauer_u120_00.txt
```

The programs print a human-readable summary and machine-readable fields such as `BEST_VALUE`, `BINS_USED`, and `RUNTIME_MS`.

## Run the complete experiment

From the repository root:

```bat
python src\python_backend\run_experiments.py
```

The script validates the expected instance counts, reference solutions, and executable paths, then runs both experiment groups. It rewrites the raw and summary CSV files under `results/`.

**Note:** The complete experiment includes repeated executions and can take time. Branch and Bound runs are limited by the configured 10-second timeout.

## Results files

- `raw_results.csv`: one row per measured execution, including status, runtime, objective, reference value, and gap.
- `summary.csv`: successful runs grouped by instance and algorithm, with median runtime, IQR, objective, and gap.

See [`docs/EXPERIMENTS.md`](docs/EXPERIMENTS.md) for the timing protocol and [`docs/RESULTS.md`](docs/RESULTS.md) for the gap definitions.

## Documentation

- [Algorithm descriptions and complexity](docs/ALGORITHMS.md)
- [Benchmark datasets and selection](docs/DATASETS.md)
- [Experimental protocol and CSV schema](docs/EXPERIMENTS.md)
- [Results overview and interpretation](docs/RESULTS.md)
- [Research paper (PDF)](docs/Knapsack_BinPacking_Final_Paper.pdf)

## Notes

- The experiment runner and C programs are configured for Windows executables.
- Knapsack inputs use integer weights, profits, and capacity in the implemented DP representation.
- Runtime boundaries differ by algorithm as described in the research paper and experiment documentation.
- The reported results describe the selected instances and current implementations; they should not be interpreted as universal rankings of the algorithms.
