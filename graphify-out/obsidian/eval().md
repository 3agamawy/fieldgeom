---
source_file: "src/prim/primitive.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L387"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[primitive.cpp]] · [src/prim/primitive.cpp:387](vscode://file/C:/Users/3agamawy/fieldgeom/src/prim/primitive.cpp:387)

```cpp
Sample eval(Shape s, const Params& k, const IVec3& p) {
  Sample out;
  out.value = range(s, k, p);
  const Foot f = foot(s, k, p);
  out.closest = f.point;
  out.face = f.face;
  // The distance grows fastest straight away from the nearest surface point (towards it, inside).
  // Too close to the surface to tell that direction, the normal of the face is the same thing.
  out.gradient = f.normal;
  IVec3 away;
  if (direction(p - f.point, away) &&
      std::max({away.x.rad(), away.y.rad(), away.z.rad()}) <= kDirectionKnown) {
    out.gradient = out.value.mid() < 0.0 ? -away.mid() : away.mid();
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-mid()_1]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[dot-rad()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Params_2]] - `references` [EXTRACTED]
- [[Sample_6]] - `references` [EXTRACTED]
- [[Shape_9]] - `references` [EXTRACTED]
- [[direction()]] - `calls` [INFERRED]
- [[foot()_1]] - `calls` [EXTRACTED]
- [[primitive.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders