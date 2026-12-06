---
source_file: "bench/harness.h"
type: "code"
community: "Expected Models Include"
location: "L62"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Models_Include
---

# Result

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Result` · in [[harness.h]] · [bench/harness.h:62](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:62)

```cpp
struct Result {
  std::string name;
  int repetitions = 0;
  double seconds_min = 0.0;
  double seconds_median = 0.0;
  std::vector<Metric> metrics;  // from the last repetition
  std::optional<Accuracy> accuracy;
  std::string no_accuracy_reason;
};
```
<!-- context:end -->

## Connections
- [[Accuracy]] - `references` [EXTRACTED]
- [[Metric]] - `references` [EXTRACTED]
- [[accuracy_1]] - `defines` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]
- [[metrics]] - `defines` [EXTRACTED]
- [[name_3]] - `defines` [EXTRACTED]
- [[no_accuracy_reason]] - `defines` [EXTRACTED]
- [[optional]] - `references` [EXTRACTED]
- [[repetitions]] - `defines` [EXTRACTED]
- [[run_benchmarks()]] - `references` [EXTRACTED]
- [[seconds_median]] - `defines` [EXTRACTED]
- [[seconds_min]] - `defines` [EXTRACTED]
- [[string_15]] - `references` [EXTRACTED]
- [[to_json()]] - `references` [EXTRACTED]
- [[vector_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Models_Include