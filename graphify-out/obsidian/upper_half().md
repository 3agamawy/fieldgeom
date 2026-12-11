---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 259"
location: "L37"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_259
---

# upper_half()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:37](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:37)

```cpp
// 1, or -1 for a direction that points to the lower half of space.
double upper_half(Vec3 d) {
  const double first = std::fabs(d.x) > 1e-4 ? d.x : (std::fabs(d.y) > 1e-4 ? d.y : d.z);
  return first < 0.0 ? -1.0 : 1.0;
}
```
<!-- context:end -->

## Connections
- [[dot-two_way()]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_259