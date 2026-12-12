---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 246"
location: "L242"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# beyond()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:242](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:242)

```cpp
// True when the field's answer at a place in the plane of a disc is not of the witness's piece:
// it names another face, or the surface nearest to the place faces another way by more than 60
// degrees (beyond a sharp edge the nearest face can still be the witness's own).
bool beyond(const Witness& w, const Vec3& normal, const eval::Sample& s) {
  if (s.status == eval::Status::Unknown || !std::isfinite(s.value)) return false;
  const double length = norm(s.gradient);
  if (!(length > 0.5) || !(norm(w.normal) > 0.5)) return false;
  if (!s.patch.none() && s.patch != w.patch) return true;
  return dot(s.gradient, normal) < 0.5 * length;
}
```
<!-- context:end -->

## Connections
- [[dot-none()]] - `calls` [INFERRED]
- [[Sample_26]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[Witness_4]] - `references` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[find_ends()]] - `calls` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[witness.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246