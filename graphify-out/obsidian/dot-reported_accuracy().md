---
source_file: "bench/harness.h"
type: "code"
community: "Expected Models Include"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Models_Include
---

# .reported_accuracy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Context::reported_accuracy` · in [[harness.h]] · [bench/harness.h:39](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:39)

```cpp
  const std::optional<Accuracy>& reported_accuracy() const { return accuracy_; }
```
<!-- context:end -->

## Connections
- [[Accuracy]] - `references` [EXTRACTED]
- [[Context]] - `method` [EXTRACTED]
- [[optional]] - `references` [EXTRACTED]
- [[run_benchmarks()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Expected_Models_Include