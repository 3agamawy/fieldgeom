---
source_file: "bench/surface_paths.cpp"
type: "code"
community: "Community 28"
location: "L85"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# seen()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface_paths.cpp]] · [bench/surface_paths.cpp:85](vscode://file/C:/Users/3agamawy/fieldgeom/bench/surface_paths.cpp:85)

```cpp
Seen seen(const Plane& pl, const Vec3& p) {
  const Vec3 rel = p - pl.origin;
  const double pp = pl.pixel * pl.pixel;
  return {dot(rel, pl.across) / pp, dot(rel, pl.down) / pp, dot(rel, pl.way)};
}
```
<!-- context:end -->

## Connections
- [[Plane]] - `references` [EXTRACTED]
- [[Seen_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[drawn()]] - `calls` [EXTRACTED]
- [[surface_paths.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28