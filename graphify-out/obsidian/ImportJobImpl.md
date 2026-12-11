---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 299"
location: "L267"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_299
---

# ImportJob::Impl

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::api::ImportJob::Impl` · in [[engine.cpp]] · [src/api/engine.cpp:267](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:267)

```cpp
// ------------------------------------------------------------------------------- import
struct ImportJob::Impl final : Job::Core {
  std::unique_ptr<io::ByteSource> source;
  io::ImportResult result;
};
```
<!-- context:end -->

## Connections
- [[ByteSource]] - `references` [EXTRACTED]
- [[Core_1]] - `inherits` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[result_3]] - `defines` [EXTRACTED]
- [[source_5]] - `defines` [EXTRACTED]
- [[unique_ptr_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_299