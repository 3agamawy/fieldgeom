---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# .no_accuracy_reason()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Context::no_accuracy_reason` · in [[harness.h]] · [bench/harness.h:40](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:40)

```cpp
  const std::string& no_accuracy_reason() const { return no_accuracy_reason_; }
```
<!-- context:end -->

## Connections
- [[Context]] - `method` [EXTRACTED]
- [[run_benchmarks()]] - `calls` [INFERRED]
- [[string_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API