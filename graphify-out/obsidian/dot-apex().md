---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L808"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .apex()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:808](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:808)

```cpp
  // The tip of a cone, when it is a point of the face.
  void apex(const PFace& f, double sense) {
    const Vec3 tip = f.g.frame.origin - (f.g.r / f.g.k) * f.g.frame.z;
    const Tri in = in_trim(d_, f, IVec3(tip));
    if (in != Tri::No) {
      const Vec3 n = in == Tri::Yes ? (-sense) * f.g.frame.z : Vec3{};
      ends_.push_back({kNoIndex, f.model_face, tip, n, norm(c_ - tip) > D_});
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-face()_2]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[in_trim()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_89