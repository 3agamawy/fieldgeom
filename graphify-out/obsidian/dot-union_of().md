---
source_file: "src/graph/graph.cpp"
type: "code"
community: "Surface and Curve Kinds"
location: "L183"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Surface_and_Curve_Kinds
---

# .union_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graph.cpp]] · [src/graph/graph.cpp:183](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/graph.cpp:183)

```cpp
  // What a union (min) of fields with these classes promises. Outside, the smaller distance is
  // the distance. Inside, min only gives the deeper penetration, which is a lower bound at best.
  static DistanceClass union_of(const std::vector<DistanceClass>& parts) {
    DistanceClass out = parts[0];
    for (std::size_t i = 1; i < parts.size(); ++i) {
      out.outside = weaker(out.outside, parts[i].outside);
      out.inside = bound_at_best(weaker(out.inside, parts[i].inside));
      out.lipschitz = std::max(out.lipschitz, parts[i].lipschitz);
      out.complete = out.complete && parts[i].complete;
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-rule()]] - `calls` [EXTRACTED]
- [[Classifier]] - `method` [EXTRACTED]
- [[DistanceClass]] - `references` [EXTRACTED]
- [[bound_at_best()]] - `calls` [INFERRED]
- [[vector_30]] - `references` [EXTRACTED]
- [[weaker()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Surface_and_Curve_Kinds