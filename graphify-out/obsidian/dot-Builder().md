---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L146"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .Builder()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:146](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:146)

```cpp
  Builder(const compile::Program& design, unsigned threads, Memory::Impl* memory)
      : design_(design), threads_(std::max(1U, threads)), memory_(memory) {}
```
<!-- context:end -->

## Connections
- [[Builder_1]] - `method` [EXTRACTED]
- [[Impl_1]] - `references` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[build()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20