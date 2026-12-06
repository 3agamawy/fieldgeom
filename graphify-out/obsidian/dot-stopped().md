---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Brief, Phases and Plan"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Brief_Phases_and_Plan
---

# .stopped()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::stopped` · in [[reader_impl.h]] · [src/step/reader_impl.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:146)

```cpp
  bool stopped();
```

Defined at [src/step/reader.cpp:353](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader.cpp:353):

```cpp
bool Reader::stopped() {
  if (cancelled_ || limit_reported_) return true;
  if (++work_ > work_limit_) {
    limit_reported_ = true;
    diags_.add(Severity::Error, "step.limit", {}, 0,
               "the file asks for far more faces and edges than it contains: the same loops or "
               "faces are referred to again and again",
               "reading of solids stops here. What was read so far is kept");
    return true;
  }
  if ((work_ & 0x3FF) == 0 && job_.cancelled()) cancelled_ = true;
  return cancelled_;
}
```
<!-- context:end -->

## Connections
- [[dot-cancelled()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [INFERRED]
- [[Reader]] - `method` [EXTRACTED]
- [[Readerbound()]] - `calls` [EXTRACTED]
- [[Readerface()]] - `calls` [EXTRACTED]
- [[Readershell()]] - `calls` [EXTRACTED]
- [[Readersolid()]] - `calls` [EXTRACTED]
- [[Readerspline()]] - `calls` [EXTRACTED]
- [[Readersurface_box()]] - `calls` [EXTRACTED]
- [[reader.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Brief_Phases_and_Plan