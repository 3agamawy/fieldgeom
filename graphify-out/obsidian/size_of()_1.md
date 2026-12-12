---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L31"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# size_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:31](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:31)

```cpp
double size_of(const compile::Program& program) {
  const double d = norm(program.bounds.hi - program.bounds.lo);
  return std::isfinite(d) && d > 0.0 ? d : 100.0;
}
```
<!-- context:end -->

## Connections
- [[Program]] - `references` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[reach()]] - `calls` [EXTRACTED]
- [[wall_at()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211