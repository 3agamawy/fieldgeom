---
source_file: "src/step/reader_impl.h"
type: "code"
community: "Exchange-File Records"
location: "L146"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Exchange-File_Records
---

# .for_each_ref()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::step::Reader::for_each_ref` · in [[reader_impl.h]] · [src/step/reader_impl.h:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_impl.h:146)

```cpp
  // Calls fn(target) for every reference the instance holds.
  template <typename Fn>
  void for_each_ref(Inst i, Fn&& fn) const;
```
<!-- context:end -->

## Connections
- [[dot-account()]] - `calls` [EXTRACTED]
- [[dot-inner()]] - `calls` [INFERRED]
- [[dot-items()_1]] - `calls` [INFERRED]
- [[dot-params()_1]] - `calls` [INFERRED]
- [[dot-records_of()]] - `calls` [INFERRED]
- [[dot-target()_1]] - `calls` [INFERRED]
- [[Inst_1]] - `references` [EXTRACTED]
- [[Reader]] - `method` [EXTRACTED]
- [[reader_impl.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/INFERRED #community/Exchange-File_Records