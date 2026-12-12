---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 322"
location: "L232"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_322
---

# least()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:232](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:232)

```cpp
double least(const fg::Interval& d) { return d.lo() > 0.0 ? d.lo() : d.hi() < 0.0 ? -d.hi() : 0.0; }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[judged()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_322