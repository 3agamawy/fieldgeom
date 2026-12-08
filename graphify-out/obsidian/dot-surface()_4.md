---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L93"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# .surface()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:93](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:93)

```cpp
  void surface(const Surface& s, double sense) {
    const Frame3& f = s.frame;
    put(static_cast<std::int64_t>(s.kind));
    if (!is_exact(s.kind)) return;
    if (s.kind == SurfaceKind::Plane) {
      direction(sense * f.z);
      length(sense * dot(f.origin - frame_->origin, f.z));
      return;
    }
    put(sense > 0.0 ? 1 : 0);
    if (s.kind == SurfaceKind::Sphere) {
      point(f.origin);
      length(s.params[0]);
      return;
    }
    if (s.kind == SurfaceKind::Torus) {
      two_way(f.z, reach_);
      point(f.origin);
      length(s.params[0]);
      length(s.params[1]);
      return;
    }
    // The file may name any point of an axis. This is the one nearest to the part's own origin.
    const double along = dot(frame_->origin - f.origin, f.z);
    point(f.origin + along * f.z);
    if (s.kind == SurfaceKind::Cylinder) {
      two_way(f.z, reach_);
      length(s.params[0]);
    } else {  // a cone grows along z
      direction(f.z);
      length(s.params[0] + along * std::tan(s.params[1]));
      length(reach_ * std::tan(s.params[1]));
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-direction()]] - `calls` [EXTRACTED]
- [[dot-face()_4]] - `calls` [EXTRACTED]
- [[dot-length()]] - `calls` [EXTRACTED]
- [[dot-point()_1]] - `calls` [EXTRACTED]
- [[dot-put()_2]] - `calls` [EXTRACTED]
- [[dot-two_way()]] - `calls` [EXTRACTED]
- [[Counter]] - `method` [EXTRACTED]
- [[Surface_17]] - `references` [EXTRACTED]
- [[dot()_3]] - `calls` [INFERRED]
- [[is_exact()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_41