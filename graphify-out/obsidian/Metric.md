---
source_file: "bench/harness.h"
type: "code"
community: "Benchmark Harness API"
location: "L20"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Benchmark_Harness_API
---

# Metric

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Metric` · in [[harness.h]] · [bench/harness.h:20](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:20)

```cpp
struct Metric {
  std::string name;
  double value = 0.0;
  std::string unit;
};
```
<!-- context:end -->

## Connections
- [[dot-metrics()]] - `references` [EXTRACTED]
- [[Context]] - `references` [EXTRACTED]
- [[Result]] - `references` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[name_4]] - `defines` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]
- [[unit]] - `defines` [EXTRACTED]
- [[value_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Benchmark_Harness_API