---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L567"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .tip()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:567](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:567)

```cpp
  // The tip of a cone, when it is a point of the face. When that cannot be told, points near it
  // are redone.
  void tip(const PFace& f, double sense) {
    const Vec3 x = f.g.frame.origin - (f.g.r / f.g.k) * f.g.frame.z;
    const Tri in = in_trim(d_, f, IVec3(x));
    if (in == Tri::Yes || (in == Tri::Maybe && box_distance(f.box, x) <= 0.0)) {
      const Vec3 n = in == Tri::Yes ? (-sense) * f.g.frame.z : Vec3{};
      t_.entries.push_back(point({x, n, f.model_face, {}}));
    } else if (in == Tri::Maybe) {
      t_.entries.push_back(use(box(brick::kRedo, {x, x}), {}, f.model_face));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-box()]] - `calls` [EXTRACTED]
- [[dot-face()_3]] - `calls` [EXTRACTED]
- [[dot-in_trim()]] - `calls` [INFERRED]
- [[dot-use()_4]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[box_distance()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_157