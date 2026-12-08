---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 116"
location: "L198"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# low_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:198](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:198)

```cpp
// Walks from (s, t) to a low point of the distance to p on the patch, sides included, and returns
// what the patch is there.
inline Jet low_point(const Control* c, int du, int dv, const Vec3& p, double& s, double& t) {
  Jet jet = evaluate(c, du, dv, s, t);
  SurfacePoint q = divided(jet);
  double far = dot(q.at - p, q.at - p);
  for (int round = 0; round < 24; ++round) {
    const Vec3 d = q.at - p;
    const double gu = dot(d, q.u);
    const double gv = dot(d, q.v);
    const double e = dot(q.u, q.u);
    const double f = dot(q.u, q.v);
    const double g = dot(q.v, q.v);
    // A parameter that stands at a side and wants to leave through it stays there.
    const bool stay_u = (s <= 0.0 && gu >= 0.0) || (s >= 1.0 && gu <= 0.0);
    const bool stay_v = (t <= 0.0 && gv >= 0.0) || (t >= 1.0 && gv <= 0.0);
    double ds = 0.0;
    double dt = 0.0;
    double a = e + dot(d, q.uu);
    double m = f + dot(d, q.uv);
    double b = g + dot(d, q.vv);
    if (!stay_u && !stay_v) {
      if (!(a > 0.0 && b > 0.0 && a * b - m * m > 1e-12 * a * b)) {
        a = e;  // not a bowl here: go down along the tangent plane instead
        m = f;
        b = g;
      }
      const double det = a * b - m * m;
      if (det > 1e-14 * a * b) {
        ds = (m * gv - b * gu) / det;
        dt = (m * gu - a * gv) / det;
      } else if (e > 0.0 || g > 0.0) {
        ds = e > 0.0 ? -gu / (2.0 * e) : 0.0;
        dt = g > 0.0 ? -gv / (2.0 * g) : 0.0;
      }
    } else if (!stay_u) {
      ds = -gu / (a > 1e-3 * e ? a : e);
    } else if (!stay_v) {
      dt = -gv / (b > 1e-3 * g ? b : g);
    }
    if (!std::isfinite(ds) || !std::isfinite(dt)) {
      break;
    }
    bool better = false;
    for (int half = 0; half < 8 && !better; ++half) {
      const double s1 = std::clamp(s + ds, 0.0, 1.0);
      const double t1 = std::clamp(t + dt, 0.0, 1.0);
      if (std::fabs(s1 - s) + std::fabs(t1 - t) < 1e-15) {
        break;
      }
      const Jet next = evaluate(c, du, dv, s1, t1);
      const SurfacePoint n = divided(next);
      const double there = dot(n.at - p, n.at - p);
      if (there < far) {
        better = true;
        const double moved = std::fabs(s1 - s) + std::fabs(t1 - t);
        s = s1;
        t = t1;
        jet = next;
        q = n;
        far = there;
        if (moved < 1e-12) {
          return jet;
        }
      }
      ds *= 0.25;
      dt *= 0.25;
    }
    if (!better) {
      break;
    }
  }
  return jet;
}
```
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[Jet]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[divided()]] - `calls` [EXTRACTED]
- [[dot()_2]] - `calls` [INFERRED]
- [[evaluate()]] - `calls` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116