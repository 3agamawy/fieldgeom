---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L737"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:737](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:737)

```cpp
  bool face(const FaceRef& ref, const Lists& lists, double H) {
    const PFace& f = d_.faces[ref.face];
    const SurfaceGeom& g = f.g;
    const double sense = d_.flip * f.sense;
    const std::size_t at = words.size();
    const Vec3 l = to_local(g.frame, c_);
    double radii = 0.0;
    std::uint32_t kind = brick::kPlane;
    std::uint32_t flags = 0;
    head(0, 0, 0, f.model_face);
    put_word(0);
    switch (g.kind) {
      case SurfaceKind::Plane:
        put(sense * g.frame.z);
        put(sense * l.z);
        break;
      case SurfaceKind::Cylinder:
        kind = brick::kCylinder;
        flags = axis(g.frame, g.r, c_, H, true, radii);
        put(sense);
        break;
      case SurfaceKind::Sphere:
        kind = brick::kSphere;
        flags = axis(g.frame, g.r, c_, H, false, radii);
        put(sense);
        break;
      case SurfaceKind::Cone: {
        kind = brick::kCone;
        const double rho = std::hypot(l.x, l.y);
        const double c1 = 1.0 / std::sqrt(1.0 + g.k * g.k);
        const double s1 = g.k * c1;
        const double up = l.z + g.r / g.k;
        const double along = rho * s1 + up * c1;
        flags = axis(g.frame, rho, c_, H, true, radii);
        put(sense);
        put(rho * c1 - up * s1);
        put(along);
        put(c1);
        put(s1);
        if (along <= H * (1.0 + 1e-6)) {
          apex(f, sense);
        }
        break;
      }
      default:
        kind = brick::kTorus;
        flags = axis(g.frame, g.big, c_, H, true, radii);
        put(sense);
        put(l.z);
        put(g.r);
        radii += g.r;
        break;
    }
    error = std::max(error, distance_error(H, D_, radii));
    cost += kind == brick::kPlane ? 1 : 2;
    std::uint32_t votes = 0;
    if (!ref.in && !f.trim.empty()) {
      const std::size_t from = words.size();
      if (!boundary(f, s_.corners[ref.face], lists, H, radii, votes)) {
        return false;
      }
      const auto length = static_cast<std::uint32_t>(words.size() - from);
      std::memcpy(&words[at + 2], &length, 4);
      cost += (votes + 1) / 2;
    }
    const std::uint32_t full = kind | flags << 4 | votes << 16;
    std::memcpy(&words[at], &full, 4);
    return true;
  }
```
<!-- context:end -->

## Connections
- [[dot-apex()]] - `calls` [EXTRACTED]
- [[dot-axis()]] - `calls` [EXTRACTED]
- [[dot-boundary()]] - `calls` [EXTRACTED]
- [[dot-head()]] - `calls` [EXTRACTED]
- [[dot-put()]] - `calls` [EXTRACTED]
- [[dot-put_word()]] - `calls` [EXTRACTED]
- [[dot-write()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[FaceRef_1]] - `references` [EXTRACTED]
- [[Lists]] - `references` [EXTRACTED]
- [[distance_error()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89