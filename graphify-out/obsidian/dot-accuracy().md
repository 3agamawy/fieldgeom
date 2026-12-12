---
source_file: "bench/harness.h"
type: "code"
community: "Community 22"
location: "L35"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_22
---

# .accuracy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Context::accuracy` · in [[harness.h]] · [bench/harness.h:35](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:35)

```cpp
  void accuracy(double error_mm, double bound_mm);
```

Defined at [bench/harness.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:146):

```cpp
void Context::accuracy(double error_mm, double bound_mm) {
  accuracy_ = Accuracy{error_mm, bound_mm};
}
```
<!-- context:end -->

## Connections
- [[Context]] - `method` [EXTRACTED]
- [[cusp()]] - `calls` [INFERRED]
- [[harness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_22