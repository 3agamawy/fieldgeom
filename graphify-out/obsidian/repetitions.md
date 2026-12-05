---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L76"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# repetitions

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[harness.h]] · [bench/harness.h:76](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:76)

```cpp
  std::string filter;    // run benchmarks whose name contains this; empty: all
  std::string commit;    // recorded in the document
  int repetitions = 3;
```
<!-- context:end -->

## Connections
- [[Options]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API