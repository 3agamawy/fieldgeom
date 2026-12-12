---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L143"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .Lowering()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:143](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:143)

```cpp
  Lowering(const Graph& g, const Resources& resources, const Sweeps& sweeps, Program& out,
           std::vector<Diagnostic>& d)
      : g_(g), resources_(resources), sweeps_(sweeps), out_(out), diagnostics_(d) {
    out_.instances.push_back({});
    instance_index_.emplace(std::vector<NodeId>{}, 0U);
  }
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[Sweeps_1]] - `references` [EXTRACTED]
- [[vector_92]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27