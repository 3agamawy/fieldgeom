---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 242"
location: "L1228"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_242
---

# .frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:1228](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:1228)

```cpp
  fg::Frame3 frame(Vec3 o) const {
    fg::Frame3 f;
    f.origin = o;
    f.z = axis;
    f.x = fg::any_perpendicular(axis);
    f.x = f.x / fg::norm(f.x);
    f.y = fg::cross(f.z, f.x);
    return f;
  }
```
<!-- context:end -->

## Connections
- [[dot-model()]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Frustum]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_242