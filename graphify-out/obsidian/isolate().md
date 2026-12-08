---
source_file: "src/brep/bezier.cpp"
type: "code"
community: "Community 178"
location: "L272"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# isolate()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bezier.cpp]] · [src/brep/bezier.cpp:272](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bezier.cpp:272)

```cpp
void isolate(const Interval* c, int n, std::vector<Zero>& out) {
  out.clear();
  Isolator(out).solve(c, n, 0.0, 1.0);
}
```
<!-- context:end -->

## Connections
- [[dot-Isolator()]] - `calls` [EXTRACTED]
- [[Interval]] - `references` [EXTRACTED]
- [[Zero]] - `references` [EXTRACTED]
- [[bezier.cpp]] - `contains` [EXTRACTED]
- [[crossings()]] - `calls` [EXTRACTED]
- [[nearest_on()_2]] - `calls` [EXTRACTED]
- [[vector_36]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178