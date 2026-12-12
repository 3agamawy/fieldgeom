---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L147"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# .fit()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport::fit` · [bench/freeform_trial.cpp:147](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:147)

```cpp
  // The polynomial through 16 places of a leaf's stretch, and how far it is off at 81 others.
  static Cubic fit(const Control* c, const PatchSurface& s, const double (&r)[4], double& off) {
    static constexpr double kAt[4] = {-0.5, -0.25, 0.25, 0.5};
    // Row k: the coefficients of the polynomial that is 1 at kAt[k] and 0 at the other three.
    double basis[4][4];
    for (int k = 0; k < 4; ++k) {
      double poly[4] = {1.0, 0.0, 0.0, 0.0};
      int degree = 0;
      for (int m = 0; m < 4; ++m) {
        if (m == k) continue;
        const double by = 1.0 / (kAt[k] - kAt[m]);
        ++degree;
        for (int i = degree; i >= 0; --i) {
          poly[i] = by * ((i > 0 ? poly[i - 1] : 0.0) - kAt[m] * poly[i]);
        }
      }
      std::copy(poly, poly + 4, basis[k]);
    }
    const auto place = [&](double a, double b) {
      return patch::divided(patch::evaluate(c, s.du, s.dv, r[0] + (a + 0.5) * (r[1] - r[0]),
                                            r[2] + (b + 0.5) * (r[3] - r[2])))
          .at;
    };
    Cubic out;
    for (int k = 0; k < 16; ++k) {
      const Vec3 at = place(kAt[k / 4], kAt[k % 4]);
      for (int m = 0; m < 16; ++m) {
        Vec3& to = out.c[m / 4][m % 4];
        to = to + (basis[k / 4][m / 4] * basis[k % 4][m % 4]) * at;
      }
    }
    off = 0.0;
    for (int k = 0; k < 81 && (s.rational || s.du > 3 || s.dv > 3); ++k) {
      const double a = (k / 9) / 8.0 - 0.5;
      const double b = (k % 9) / 8.0 - 0.5;
      Vec3 at;
      for (int i = 3; i >= 0; --i) {
        const Vec3* q = out.c[i];
        at = a * at + (q[0] + b * (q[1] + b * (q[2] + b * q[3])));
      }
      off = std::max(off, 1.5 * norm(at - place(a, b)));
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-cut()_1]] - `calls` [EXTRACTED]
- [[Control]] - `references` [EXTRACTED]
- [[Cubic]] - `references` [EXTRACTED]
- [[PatchExport_1]] - `method` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_210