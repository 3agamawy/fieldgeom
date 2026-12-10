---
source_file: "bench/harness.h"
type: "code"
community: "Community 251"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_251
---

# .no_accuracy()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::bench::Context::no_accuracy` · in [[harness.h]] · [bench/harness.h:36](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.h:36)

```cpp
  void no_accuracy(std::string_view reason);
```

Defined at [bench/harness.cpp:150](vscode://file/C:/Users/3agamawy/fieldgeom/bench/harness.cpp:150):

```cpp
void Context::no_accuracy(std::string_view reason) { no_accuracy_reason_ = std::string(reason); }
```
<!-- context:end -->

## Connections
- [[Context]] - `method` [EXTRACTED]
- [[harness.cpp]] - `contains` [EXTRACTED]
- [[probe_model()]] - `calls` [INFERRED]
- [[string_view_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_251