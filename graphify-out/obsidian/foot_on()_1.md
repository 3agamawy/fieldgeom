---
source_file: "src/brep/curvature.cpp"
type: "code"
community: "Community 56"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_56
---

# foot_on()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcurvature.cpp]] · [src/brep/curvature.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/curvature.cpp:191)

```cpp
SurfaceFoot foot_on(const FaceSurface& s, const Vec3& p) {
  SurfaceFoot out;
  if (!s.found) return out;
  if (s.free != nullptr) {
    const PatchFoot foot = s.free->nearest_untrimmed(p);
    if (!(norm(foot.normal) > 0.0)) return out;
    out.found = true;
    out.point = foot.at;
    out.normal = foot.normal;
    return out;
  }
  const Foot foot = brep::foot(s.g, p);
  const Vec3 n = foot.normal.mid();
  const double length = norm(n);
  if (!(length > 0.0) || !std::isfinite(length) || !is_finite(foot.point.mid())) return out;
  out.found = true;
  out.point = foot.point.mid();
  out.normal = n / length;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-mid()]] - `calls` [INFERRED]
- [[FaceSurface]] - `references` [EXTRACTED]
- [[PatchFace]] - `references` [INFERRED]
- [[SurfaceFoot]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[brepcurvature.cpp]] - `contains` [EXTRACTED]
- [[is_finite()]] - `calls` [INFERRED]
- [[norm()_2]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_56