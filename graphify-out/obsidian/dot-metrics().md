---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# .metrics()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Context::metrics` · in [[harness.h]] · [bench/harness.h:38](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:38)

```cpp
  const std::vector<Metric>& metrics() const { return metrics_; }
```
<!-- context:end -->

## Connections
- [[Context]] - `method` [EXTRACTED]
- [[Metric]] - `references` [EXTRACTED]
- [[run_benchmarks()]] - `calls` [INFERRED]
- [[vector_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API