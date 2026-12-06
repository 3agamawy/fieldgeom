---
source_file: "bench/harness.h"
type: "code"
community: "Expected Models Include"
location: "L26"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Models_Include
---

# Accuracy

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Accuracy` · in [[harness.h]] · [bench/harness.h:26](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:26)

```cpp
struct Accuracy {
  double error_mm = 0.0;  // measured difference from the reference
  double bound_mm = 0.0;  // error bound reported by the code under test
};
```
<!-- context:end -->

## Connections
- [[dot-reported_accuracy()]] - `references` [EXTRACTED]
- [[Benchmark harness contract every result records time and accuracy fields, in one JSON document]] - `implements` [INFERRED]
- [[Context]] - `references` [EXTRACTED]
- [[Result]] - `references` [EXTRACTED]
- [[bound_mm]] - `defines` [EXTRACTED]
- [[error_mm]] - `defines` [EXTRACTED]
- [[harness.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Models_Include