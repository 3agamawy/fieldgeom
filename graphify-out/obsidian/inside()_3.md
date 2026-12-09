---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 320"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_320
---

# inside()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:39)

```cpp
Frame3 inside(const Frame3& outer, double scale, const Frame3& f) {
  return {to_world(outer, scale * f.origin), turned(outer, f.x), turned(outer, f.y),
          turned(outer, f.z)};
}
```
<!-- context:end -->

## Connections
- [[dot-build()_3]] - `calls` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[fingerprint()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[to_world()_1]] - `calls` [INFERRED]
- [[turned()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_320