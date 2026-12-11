---
source_file: "src/brep/fingerprint_text.cpp"
type: "code"
community: "Community 186"
location: "L222"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_186
---

# .frame()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_text.cpp]] · [src/brep/fingerprint_text.cpp:222](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint_text.cpp:222)

```cpp
  Frame3 frame(Vec3 origin, Vec3 z, Vec3 x) {
    Frame3 f;
    double skew = 0.0;
    good_ = good_ && norm(z) > 0.5 && make_frame(origin, z, x, f, skew);
    return f;
  }
```
<!-- context:end -->

## Connections
- [[dot-frame()_3]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Line]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[any_perpendicular()]] - `calls` [INFERRED]
- [[make_frame()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_186