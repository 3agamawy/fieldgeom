---
source_file: "bench/harness.h"
type: "code"
community: "Core Headers and Tests"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Core_Headers_and_Tests
---

# harness.h

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [bench/harness.h](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h) · 98 lines

Recent commits:

- 2026-12-03 · `f643d8e` · Build M0: CMake skeleton, test runner and empty benchmark harness

Opening comment:

```cpp
// Benchmark harness for fieldgeom. Internal to the fg_bench executable, not library API.
//
// A benchmark is a named function that receives a Context and reports named numbers. Every
// benchmark must report how accurate its computation was, or state why accuracy does not apply,
// because comparisons in this project are made at equal accuracy (docs/specs/M0.md).
//
// Benchmarks are registered explicitly in main.cpp. There is no static registration and no global
// state.
```

> [!abstract]- Full source (98 lines)
> ```cpp
> // Benchmark harness for fieldgeom. Internal to the fg_bench executable, not library API.
> //
> // A benchmark is a named function that receives a Context and reports named numbers. Every
> // benchmark must report how accurate its computation was, or state why accuracy does not apply,
> // because comparisons in this project are made at equal accuracy (docs/specs/M0.md).
> //
> // Benchmarks are registered explicitly in main.cpp. There is no static registration and no global
> // state.
> #pragma once
>
> #include <cstdint>
> #include <functional>
> #include <optional>
> #include <string>
> #include <string_view>
> #include <vector>
>
> namespace fg::bench {
>
> struct Metric {
>   std::string name;
>   double value = 0.0;
>   std::string unit;
> };
>
> struct Accuracy {
>   double error_mm = 0.0;  // measured difference from the reference
>   double bound_mm = 0.0;  // error bound reported by the code under test
> };
>
> // Handed to a benchmark body. Collects what the body reports.
> class Context {
>  public:
>   void metric(std::string_view name, double value, std::string_view unit);
>   void accuracy(double error_mm, double bound_mm);
>   void no_accuracy(std::string_view reason);
>
>   const std::vector<Metric>& metrics() const { return metrics_; }
>   const std::optional<Accuracy>& reported_accuracy() const { return accuracy_; }
>   const std::string& no_accuracy_reason() const { return no_accuracy_reason_; }
>
>  private:
>   std::vector<Metric> metrics_;
>   std::optional<Accuracy> accuracy_;
>   std::string no_accuracy_reason_;
> };
>
> struct Benchmark {
>   std::string name;
>   std::function<void(Context&)> body;
> };
>
> class Registry {
>  public:
>   void add(std::string name, std::function<void(Context&)> body);
>   const std::vector<Benchmark>& all() const { return benchmarks_; }
>
>  private:
>   std::vector<Benchmark> benchmarks_;
> };
>
> struct Result {
>   std::string name;
>   int repetitions = 0;
>   double seconds_min = 0.0;
>   double seconds_median = 0.0;
>   std::vector<Metric> metrics;  // from the last repetition
>   std::optional<Accuracy> accuracy;
>   std::string no_accuracy_reason;
> };
>
> struct Options {
>   std::string out_path;  // empty: write the document to standard output
>   std::string filter;    // run benchmarks whose name contains this; empty: all
>   std::string commit;    // recorded in the document
>   int repetitions = 3;
>   bool list = false;
> };
>
> struct BuildInfo {
>   std::string library_version;
>   std::string compiler;
>   std::string build_type;
> };
>
> // Runs the selected benchmarks. Throws std::runtime_error if a benchmark reports neither an
> // accuracy nor a reason for having none.
> std::vector<Result> run_benchmarks(const Registry& registry, const Options& options);
>
> // The output document. Schema version 1.
> std::string to_json(const BuildInfo& build, const Options& options,
>                     const std::vector<Result>& results, std::uint64_t peak_memory_bytes,
>                     std::int64_t unix_time);
>
> // Parses the command line, runs, writes the document. Returns the process exit code.
> int run(const Registry& registry, int argc, char** argv);
>
> }  // namespace fg::bench
> ```
<!-- context:end -->

## Connections
- [[Accuracy]] - `contains` [EXTRACTED]
- [[Benchmark]] - `contains` [EXTRACTED]
- [[BuildInfo]] - `contains` [EXTRACTED]
- [[Context]] - `contains` [EXTRACTED]
- [[Metric]] - `contains` [EXTRACTED]
- [[Options]] - `contains` [EXTRACTED]
- [[Registry]] - `contains` [EXTRACTED]
- [[Result]] - `contains` [EXTRACTED]
- [[benchmain.cpp]] - `imports` [EXTRACTED]
- [[bench_harness_test.cpp]] - `imports` [EXTRACTED]
- [[cstdint]] - `imports` [EXTRACTED]
- [[functional]] - `imports` [EXTRACTED]
- [[harness.cpp]] - `imports` [EXTRACTED]
- [[optional_1]] - `imports` [EXTRACTED]
- [[string_39]] - `imports` [EXTRACTED]
- [[string_view_21]] - `imports` [EXTRACTED]
- [[vector_42]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Core_Headers_and_Tests