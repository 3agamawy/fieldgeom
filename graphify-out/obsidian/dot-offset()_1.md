---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L193"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# .offset()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:193](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:193)

```cpp
  static DistanceClass offset(const DistanceClass& c, double r) {
    if (r == 0.0) {
      return c;
    }
    // Growing moves the surface to where the outside value equals r, so the outside must be the
    // true distance, or the surface is in the wrong place. Shrinking needs the same of the inside.
    const DistanceKind moved = r > 0.0 ? c.outside : c.inside;
    if (moved != DistanceKind::Exact || !c.complete) {
      return no_promise();
    }
    if (r > 0.0) {
      return {DistanceKind::Exact, bound_at_best(c.inside), c.lipschitz, true};
    }
    return {bound_at_best(c.outside), DistanceKind::Exact, c.lipschitz, true};
  }
```
<!-- context:end -->

## Connections
- [[dot-rule()]] - `calls` [EXTRACTED]
- [[Classifier]] - `method` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[bound_at_best()]] - `calls` [INFERRED]
- [[no_promise()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds