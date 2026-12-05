---
source_file: "bench/harness.cpp"
type: "code"
community: "Benchmark Harness API"
location: "L136"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# is_selected()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.cpp]] · [bench/harness.cpp:136](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:136)

```cpp
bool is_selected(const Benchmark& benchmark, const Options& options) {
  return options.filter.empty() || benchmark.name.find(options.filter) != std::string::npos;
}
```
<!-- context:end -->

## Connections
- [[Benchmark]] - `references` [EXTRACTED]
- [[Options]] - `references` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[run_benchmarks()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API