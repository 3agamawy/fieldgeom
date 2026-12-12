---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L231"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# .fit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::fit` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:231](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:231)

```cpp
  // The polynomial through 16 places, about `centre`, and how far from the patch it can be.
  Cubic fit(const std::vector<Control>& c, const Vec3& centre, double& off) const {
    const auto columns = static_cast<std::size_t>(s_.dv) + 1;
    std::vector<Control> near(c);  // about the centre
    double least = std::numeric_limits<double>::infinity();
    for (Control& k : near) {
      k = {k.x - centre.x * k.w, k.y - centre.y * k.w, k.z - centre.z * k.w, k.w};
      least = std::min(least, k.w);
    }
    Cubic out;
    Vec3 control[4][4];
    for (int k = 0; k < 16; ++k) {
      Control sum{0.0, 0.0, 0.0, 0.0};
      for (std::size_t i = 0; i < size_; ++i) {
        patch::add(sum, at_u_[k / 4][i / columns] * at_v_[k % 4][i % columns], near[i]);
      }
      const Vec3 at = patch::place(sum);
      for (int m = 0; m < 16; ++m) {
        Vec3& p = out.c[m / 4][m % 4];
        p = p + (power_[k / 4][m / 4] * power_[k % 4][m % 4]) * at;
        Vec3& q = control[m / 4][m % 4];
        q = q + (control_[k / 4][m / 4] * control_[k % 4][m % 4]) * at;
      }
    }
    Vec3 rest[(kMaxSurfaceDegree + 4) * (kMaxSurfaceDegree + 4)];
    const std::size_t row = columns + 3;
    for (std::size_t i = 0; i < size_; ++i) {
      const Control& k = near[i];
      for (std::size_t m = 0; m < 16; ++m) {
        const double by = raise_u_[i / columns][m / 4] * raise_v_[i % columns][m % 4];
        const Vec3 d = Vec3{k.x, k.y, k.z} - k.w * control[m / 4][m % 4];
        Vec3& to = rest[(i / columns + m / 4) * row + i % columns + m % 4];
        to = to + by * d;
      }
    }
    off = 0.0;
    for (std::size_t i = 0; i < (static_cast<std::size_t>(s_.du) + 4) * row; ++i) {
      off = std::max(off, norm(rest[i]));
    }
    off = off / least;
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_2]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[Cubic_1]] - `references` [EXTRACTED]
- [[PatchExport]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[vector_87]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26