# Benchmark Datasets

The project evaluates 30 selected 0–1 Knapsack instances and 30 selected one-dimensional Bin Packing instances. Reference optima are used to calculate solution gaps.

## 0–1 Knapsack

The selected instances come from Pisinger's benchmark collections:

| Group | Number of instances |
|---|---:|
| Low-dimensional | 9 |
| Large-scale | 21 |
| **Total** | **30** |

The corresponding input files are stored under:

- `data/knapsack/Pisinger/low-dimensional/`
- `data/knapsack/Pisinger/large_scale/`

Reference optimum files are stored in the matching directories:

- `data/knapsack/Pisinger/low-dimensional-optimum/`
- `data/knapsack/Pisinger/large_scale-optimum/`

The experiment runner discovers input files from the two input directories and looks up each optimum by matching filename in the relevant optimum directory.

One low-dimensional instance with non-integer item data was excluded from this integer-based implementation's selected sample.

## One-Dimensional Bin Packing

The 30 selected instances are grouped as follows:

| Benchmark family | Instances |
|---|---:|
| Falkenauer U | 5 |
| Falkenauer T | 5 |
| Scholl | 6 |
| Hard28 | 14 |
| **Total** | **30** |

Input files are stored in their family-specific folders under `data/bin_packing/`.

The reference optimum for each selected Bin Packing file is defined in the `BIN_PACKING_OPTIMUM` mapping inside `src/python_backend/run_experiments.py`. The workbook `data/bin_packing/Solutions.xlsx` is also included in the repository.

## Input representation

The C programs read a text file path supplied as the only command-line argument.

- Knapsack input begins with the number of items and capacity, followed by item weight/profit data.
- Bin Packing input begins with the number of items and bin capacity, followed by item weights.

The exact parsing logic is implemented in the corresponding C source files. Inputs should retain the integer representation expected by those parsers.

## Reproducibility note

The benchmark selection and reference values are part of the experiment configuration. If the selected files or optimum mappings are changed, the resulting experiment is no longer the same evaluation reported in the included paper.
