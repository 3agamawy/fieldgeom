---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L156"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# run_benchmarks()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:156](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:156)

```cpp
std::vector<Result> run_benchmarks(const Registry& registry, const Options& options) {
  std::vector<Result> results;
  for (const Benchmark& benchmark : registry.all()) {
    if (!is_selected(benchmark, options)) {
      continue;
    }
    Result result;
    result.name = benchmark.name;
    result.repetitions = options.repetitions;
    std::vector<double> seconds;
    for (int repetition = 0; repetition < options.repetitions; ++repetition) {
      Context context;
      const auto start = std::chrono::steady_clock::now();
      benchmark.body(context);
      const auto stop = std::chrono::steady_clock::now();
      seconds.push_back(std::chrono::duration<double>(stop - start).count());
      if (repetition + 1 == options.repetitions) {
        if (!context.reported_accuracy() && context.no_accuracy_reason().empty()) {
          throw std::runtime_error("benchmark '" + benchmark.name +
                                   "' reported neither an accuracy nor a reason for having none");
        }
        result.metrics = context.metrics();
        result.accuracy = context.reported_accuracy();
        result.no_accuracy_reason = context.no_accuracy_reason();
      }
    }
    std::sort(seconds.begin(), seconds.end());
    const std::size_t count = seconds.size();
    result.seconds_min = seconds.front();
    result.seconds_median =
        (count % 2 == 1) ? seconds[count / 2] : 0.5 * (seconds[count / 2 - 1] + seconds[count / 2]);
    results.push_back(std::move(result));
  }
  return results;
}
```
<!-- context:end -->

## Connections
- [[dot-all()]] - `calls` [INFERRED]
- [[dot-metrics()]] - `calls` [INFERRED]
- [[dot-no_accuracy_reason()]] - `calls` [INFERRED]
- [[dot-reported_accuracy()]] - `calls` [INFERRED]
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - `implements` [INFERRED]
- [[Options]] - `references` [EXTRACTED]
- [[Registry]] - `references` [EXTRACTED]
- [[Result]] - `references` [EXTRACTED]
- [[T5 benchmarks use an in-house harness with JSON output]] - `rationale_for` [INFERRED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[is_selected()]] - `calls` [EXTRACTED]
- [[run()]] - `calls` [EXTRACTED]
- [[vector_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API