---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L443"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# .world_box()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:443](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:443)

```cpp
  // A world box around a box of the leaf's own frame.
  static Box3 world_box(const Placement& place, const Box3& own) {
    Box3 out = Box3::everything();
    if (own.is_finite()) {
      for (int corner = 0; corner < 8; ++corner) {
        const Vec3 q{(corner & 1) != 0 ? own.hi.x : own.lo.x,
                     (corner & 2) != 0 ? own.hi.y : own.lo.y,
                     (corner & 4) != 0 ? own.hi.z : own.lo.z};
        const Box3 at = to_world(place, IVec3(q)).box();
        out = corner == 0 ? at : hull(out, at);
      }
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-everything()]] - `calls` [EXTRACTED]
- [[dot-face_set()]] - `calls` [EXTRACTED]
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[dot-primitive()]] - `calls` [EXTRACTED]
- [[dot-sweep()]] - `calls` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Lowering]] - `method` [EXTRACTED]
- [[Placement_3]] - `references` [EXTRACTED]
- [[to_world()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27