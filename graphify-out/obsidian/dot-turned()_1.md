---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L84"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .turned()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:84](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:84)

```cpp
  Vec3 turned(Vec3 d) const { return {dot(d, frame_->x), dot(d, frame_->y), dot(d, frame_->z)}; }
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-two_way()]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41