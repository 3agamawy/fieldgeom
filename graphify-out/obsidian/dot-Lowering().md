---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# .Lowering()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:140](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:140)

```cpp
  Lowering(const Graph& g, const Resources& resources, Program& out, std::vector<Diagnostic>& d)
      : g_(g), resources_(resources), out_(out), diagnostics_(d) {
    out_.instances.push_back({});
  }
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[Graph]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Resources]] - `references` [EXTRACTED]
- [[vector_46]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers