---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L56"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# .all()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Registry::all` · in [[harness.h]] · [bench/harness.h:56](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:56)

```cpp
  const std::vector<Benchmark>& all() const { return benchmarks_; }
```
<!-- context:end -->

## Connections
- [[Benchmark]] - `references` [EXTRACTED]
- [[Registry]] - `method` [EXTRACTED]
- [[run()]] - `calls` [INFERRED]
- [[run_benchmarks()]] - `calls` [INFERRED]
- [[vector_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API