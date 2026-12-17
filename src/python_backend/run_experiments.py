import csv
import re
import subprocess
import statistics
from pathlib import Path


# ==========================================
# PROJECT PATHS
# ==========================================

ROOT = Path(__file__).resolve().parents[2]

DATA_DIR = ROOT / "data"
SRC_DIR = ROOT / "src"
RESULTS_DIR = ROOT / "results"


KNAPSACK_OPTIMUM_DIRS = {
    "low-dimensional": (
        DATA_DIR / "knapsack/Pisinger/low-dimensional-optimum"
    ),
    "large_scale": (
        DATA_DIR / "knapsack/Pisinger/large_scale-optimum"
    )
}


# ==========================================
# EXPERIMENT SETTINGS
# ==========================================

REPEATS = 5
TIMEOUT_SECONDS = 10
WARMUP_RUNS = 1

EXPECTED_INSTANCES = {
    "knapsack": 30,
    "bin_packing": 30
}


# ==========================================
# BIN PACKING REFERENCE SOLUTIONS
# ==========================================

BIN_PACKING_OPTIMUM = {
    "Falkenauer_u120_00.txt": 48,
    "Falkenauer_u250_00.txt": 99,
    "Falkenauer_u500_00.txt": 198,
    "Falkenauer_u1000_00.txt": 399,
    "Falkenauer_u1000_01.txt": 406,

    "Falkenauer_t60_00.txt": 20,
    "Falkenauer_t120_00.txt": 40,
    "Falkenauer_t249_00.txt": 83,
    "Falkenauer_t501_00.txt": 167,
    "Falkenauer_t501_01.txt": 167,

    "N1C1W1_C.txt": 20,
    "N3C2W2_J.txt": 107,
    "N4C3W4_T.txt": 216,

    "N1W1B1R0.txt": 18,
    "N3W2B1R9.txt": 41,
    "N4W4B2R9.txt": 56,

    "HARD0.txt": 56,
    "HARD1.txt": 57,
    "HARD2.txt": 56,
    "HARD3.txt": 55,

    "Hard28_BPP645.txt": 58,
    "Hard28_BPP14.txt": 62,
    "Hard28_BPP60.txt": 63,
    "Hard28_BPP13.txt": 67,
    "Hard28_BPP47.txt": 71,
    "Hard28_BPP181.txt": 72,
    "Hard28_BPP640.txt": 74,
    "Hard28_BPP716.txt": 76,
    "Hard28_BPP419.txt": 80,
    "Hard28_BPP175.txt": 84,
}


# ==========================================
# ALGORITHMS
# ==========================================

ALGORITHMS = {

    "knapsack": {

        "dynamic_programming": {
            "exe": (
                SRC_DIR /
                "knapsack/dynamic_programming/dynamic_programming.exe"
            ),
            "output_pattern": r"BEST_VALUE=(\d+)"
        },

        "branch_and_bound": {
            "exe": (
                SRC_DIR /
                "knapsack/branch_and_bound/branch_and_bound.exe"
            ),
            "output_pattern": r"BEST_VALUE=(\d+)"
        },

        "greedy": {
            "exe": (
                SRC_DIR /
                "knapsack/greedy/greedy.exe"
            ),
            "output_pattern": r"BEST_VALUE=(\d+)"
        }
    },

    "bin_packing": {

        "first_fit": {
            "exe": (
                SRC_DIR /
                "bin_packing/first_fit/first_fit.exe"
            ),
            "output_pattern": r"BINS_USED=(\d+)"
        },

        "first_fit_decreasing": {
            "exe": (
                SRC_DIR /
                "bin_packing/first_fit_decreasing/first_fit_decreasing.exe"
            ),
            "output_pattern": r"BINS_USED=(\d+)"
        }
    }
}


RUNTIME_PATTERN = r"RUNTIME_MS=([0-9]+(?:\.[0-9]+)?)"


# ==========================================
# FIND DATASETS
# ==========================================

def get_knapsack_instances():

    folders = [
        DATA_DIR / "knapsack/Pisinger/low-dimensional",
        DATA_DIR / "knapsack/Pisinger/large_scale"
    ]

    instances = []

    for folder in folders:

        if not folder.exists():
            print(f"Warning: Folder not found: {folder}")
            continue

        for file in sorted(folder.iterdir()):

            if file.is_file():
                instances.append(file)

    return instances


def get_knapsack_optimum(instance):

    if "low-dimensional" in instance.parts:

        optimum_dir = KNAPSACK_OPTIMUM_DIRS["low-dimensional"]

    else:

        optimum_dir = KNAPSACK_OPTIMUM_DIRS["large_scale"]

    optimum_file = optimum_dir / instance.name

    if not optimum_file.exists():
        return None

    try:

        return int(optimum_file.read_text().strip())

    except ValueError:

        print(f"Invalid optimum file: {optimum_file}")
        return None


def get_bin_packing_instances():

    folders = [
        DATA_DIR / "bin_packing/Falkenauer_U",
        DATA_DIR / "bin_packing/Falkenauer_T",
        DATA_DIR / "bin_packing/Scholl",
        DATA_DIR / "bin_packing/Hard28"
    ]

    instances = []

    for folder in folders:

        if not folder.exists():
            print(f"Warning: Folder not found: {folder}")
            continue

        for file in sorted(folder.glob("*.txt")):

            if file.name in BIN_PACKING_OPTIMUM:
                instances.append(file)

    return instances


# ==========================================
# VALIDATE EXPERIMENT SETUP
# ==========================================

def validate_setup(problem_name, instances):

    expected_count = EXPECTED_INSTANCES[problem_name]

    if len(instances) != expected_count:

        raise RuntimeError(
            f"{problem_name}: Expected {expected_count} instances, "
            f"but found {len(instances)}."
        )

    print(f"{problem_name}: Instance count verified ({len(instances)}).")

    # Check reference solutions

    for instance in instances:

        if problem_name == "knapsack":

            reference = get_knapsack_optimum(instance)

        else:

            reference = BIN_PACKING_OPTIMUM.get(instance.name)

        if reference is None:

            raise RuntimeError(
                f"Missing reference solution for: {instance.name}"
            )

    print(f"{problem_name}: All reference solutions verified.")

    # Check executables

    for algorithm_name, config in ALGORITHMS[problem_name].items():

        executable = config["exe"]

        if not executable.exists():

            raise RuntimeError(
                f"Missing executable for {algorithm_name}: {executable}"
            )

    print(f"{problem_name}: All executables verified.")


# ==========================================
# RUN ONE EXPERIMENT
# ==========================================

def run_algorithm(executable, instance, output_pattern):

    try:

        process = subprocess.run(
            [str(executable), str(instance)],
            capture_output=True,
            text=True,
            timeout=TIMEOUT_SECONDS
        )

        if process.returncode != 0:

            return {
                "status": "ERROR",
                "runtime_ms": None,
                "objective": None,
                "output": process.stderr
            }

        objective_match = re.search(
            output_pattern,
            process.stdout
        )

        runtime_match = re.search(
            RUNTIME_PATTERN,
            process.stdout
        )

        if not objective_match or not runtime_match:

            return {
                "status": "INVALID_OUTPUT",
                "runtime_ms": None,
                "objective": None,
                "output": process.stdout
            }

        runtime_ms = float(runtime_match.group(1))

        if runtime_ms < 0:

            return {
                "status": "INVALID_OUTPUT",
                "runtime_ms": None,
                "objective": None,
                "output": process.stdout
            }

        return {
            "status": "SUCCESS",
            "runtime_ms": runtime_ms,
            "objective": int(objective_match.group(1)),
            "output": process.stdout
        }

    except subprocess.TimeoutExpired:

        return {
            "status": "TIMEOUT",
            "runtime_ms": None,
            "objective": None,
            "output": ""
        }

    except Exception as error:

        return {
            "status": "ERROR",
            "runtime_ms": None,
            "objective": None,
            "output": str(error)
        }


# ==========================================
# CALCULATE GAP
# ==========================================

def calculate_gap(problem_name, objective, reference):

    if objective is None or reference is None:
        return None

    if problem_name == "knapsack":

        # Maximization problem
        return reference - objective

    elif problem_name == "bin_packing":

        # Minimization problem
        return objective - reference

    return None


# ==========================================
# RUN ALL EXPERIMENTS
# ==========================================

def run_experiments(problem_name, instances):

    problem_results_dir = RESULTS_DIR / problem_name
    problem_results_dir.mkdir(parents=True, exist_ok=True)

    raw_results = []

    algorithms = ALGORITHMS[problem_name]

    total = len(instances) * len(algorithms) * REPEATS
    current = 0

    for instance in instances:

        for algorithm_name, config in algorithms.items():

            executable = config["exe"]
            pattern = config["output_pattern"]

            # ------------------------------
            # WARM-UP RUNS
            # ------------------------------

            for warmup_run in range(1, WARMUP_RUNS + 1):

                print(
                    f"\nWarm-up {warmup_run}/{WARMUP_RUNS} | "
                    f"{algorithm_name} | {instance.name}"
                )

                warmup_result = run_algorithm(
                    executable,
                    instance,
                    pattern
                )

                if warmup_result["status"] != "SUCCESS":

                    print(
                        f"Warm-up status: {warmup_result['status']}"
                    )

            # ------------------------------
            # MEASURED RUNS
            # ------------------------------

            for repeat in range(1, REPEATS + 1):

                current += 1

                print(
                    f"[{current}/{total}] "
                    f"{problem_name} | "
                    f"{algorithm_name} | "
                    f"{instance.name} | "
                    f"Run {repeat}"
                )

                result = run_algorithm(
                    executable,
                    instance,
                    pattern
                )

                # Get reference solution

                if problem_name == "knapsack":

                    reference = get_knapsack_optimum(instance)

                else:

                    reference = BIN_PACKING_OPTIMUM.get(instance.name)

                objective = result["objective"]

                gap = calculate_gap(
                    problem_name,
                    objective,
                    reference
                )

                raw_results.append({

                    "problem": problem_name,
                    "instance": instance.name,
                    "algorithm": algorithm_name,
                    "run": repeat,

                    "status": result["status"],
                    "runtime_ms": result["runtime_ms"],

                    "objective": objective,
                    "reference": reference,
                    "gap": gap

                })

    return raw_results


# ==========================================
# SAVE RAW RESULTS
# ==========================================

def save_raw_results(problem_name, results):

    output_file = RESULTS_DIR / problem_name / "raw_results.csv"

    if not results:

        print(f"No results to save for {problem_name}")
        return

    with open(output_file, "w", newline="", encoding="utf-8") as file:

        writer = csv.DictWriter(
            file,
            fieldnames=results[0].keys()
        )

        writer.writeheader()
        writer.writerows(results)

    print(f"\nRaw results saved: {output_file}")


# ==========================================
# GENERATE SUMMARY
# ==========================================

def calculate_iqr(times):

    if len(times) < 4:
        return None

    sorted_times = sorted(times)

    q1 = statistics.median(
        sorted_times[:len(sorted_times) // 2]
    )

    q3 = statistics.median(
        sorted_times[(len(sorted_times) + 1) // 2:]
    )

    return q3 - q1


def generate_summary(problem_name, results):

    groups = {}

    for row in results:

        if row["status"] != "SUCCESS":
            continue

        key = (row["instance"], row["algorithm"])

        if key not in groups:
            groups[key] = []

        groups[key].append(row)

    summary = []

    for (instance, algorithm), rows in groups.items():

        times = [
            row["runtime_ms"]
            for row in rows
            if row["runtime_ms"] is not None
        ]

        objectives = [
            row["objective"]
            for row in rows
            if row["objective"] is not None
        ]

        gaps = [
            row["gap"]
            for row in rows
            if row["gap"] is not None
        ]

        if not times:
            continue

        median_time = statistics.median(times)

        iqr = calculate_iqr(times)

        summary.append({

            "instance": instance,
            "algorithm": algorithm,

            "successful_runs": len(rows),

            "median_runtime_ms": median_time,
            "iqr_runtime_ms": iqr,

            "objective": objectives[0] if objectives else None,
            "gap": gaps[0] if gaps else None

        })

    output_file = RESULTS_DIR / problem_name / "summary.csv"

    if not summary:

        print(f"No successful results to summarize for {problem_name}")
        return

    with open(output_file, "w", newline="", encoding="utf-8") as file:

        writer = csv.DictWriter(
            file,
            fieldnames=summary[0].keys()
        )

        writer.writeheader()
        writer.writerows(summary)

    print(f"Summary saved: {output_file}")


# ==========================================
# MAIN
# ==========================================

def main():

    print("\n========== VALIDATING PROJECT ==========\n")

    knapsack_instances = get_knapsack_instances()
    bin_packing_instances = get_bin_packing_instances()

    validate_setup("knapsack", knapsack_instances)
    validate_setup("bin_packing", bin_packing_instances)

    RESULTS_DIR.mkdir(parents=True, exist_ok=True)

    # ------------------------------
    # KNAPSACK
    # ------------------------------

    print("\n========== KNAPSACK ==========\n")

    print(f"Found {len(knapsack_instances)} Knapsack instances")

    knapsack_results = run_experiments(
        "knapsack",
        knapsack_instances
    )

    save_raw_results("knapsack", knapsack_results)

    generate_summary("knapsack", knapsack_results)

    # ------------------------------
    # BIN PACKING
    # ------------------------------

    print("\n========== BIN PACKING ==========\n")

    print(f"Found {len(bin_packing_instances)} Bin Packing instances")

    bin_packing_results = run_experiments(
        "bin_packing",
        bin_packing_instances
    )

    save_raw_results("bin_packing", bin_packing_results)

    generate_summary("bin_packing", bin_packing_results)

    # ------------------------------
    # FINISHED
    # ------------------------------

    print("\n========== EXPERIMENTS FINISHED ==========\n")


if __name__ == "__main__":
    main()