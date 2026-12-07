---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 89"
location: "L567"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_89
---

# .axis()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:567](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:567)

```cpp
  // a z R c: an axis as radial() reads it. X: how far from `from` points are asked about.
  std::uint32_t axis(const Frame3& f, double r, const Vec3& from, double X, bool with_z,
                     double& radii) {
    Vec3 l = to_local(f, from);
    if (with_z) {
      l.z = 0.0;
    }
    const double rho = norm(l);
    put(rotate(f, l));
    if (with_z) {
      put(f.z);
    }
    put(r);
    put(rho - r);
    const bool direct = rho < 4.0 * X;
    if (direct) {
      radii = std::max(radii, r);
    }
    return direct ? brick::kDirect : 0U;
  }
```
<!-- context:end -->

## Connections
- [[dot-curve()_1]] - `calls` [EXTRACTED]
- [[dot-face()_2]] - `calls` [EXTRACTED]
- [[dot-link()_1]] - `calls` [EXTRACTED]
- [[dot-put()]] - `calls` [EXTRACTED]
- [[Encoder]] - `method` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[rotate()]] - `calls` [INFERRED]
- [[uint32_t_48]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_89