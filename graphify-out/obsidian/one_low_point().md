---
source_file: "src/brep/patch_math.h"
type: "code"
community: "Community 116"
location: "L275"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# one_low_point()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_math.h]] · [src/brep/patch_math.h:275](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:275)

```cpp
// Is it proven that the distance to p has one low point on the patch, sides included? `jet` is
// the patch at (s, t), where the surface is r from p. `lower` receives a lower bound of the
// distance anywhere on the patch, proven or not. `err`: how far places of the patch may be off.
// patch.cpp explains the proof.
inline bool one_low_point(const Control* c, int du, int dv, const Vec3& p, const Jet& jet, double r,
                          double s, double t, double err, double& lower) {
  constexpr int kWide = 2 * kMaxSurfaceDegree + 1;
  const int size = (du + 1) * (dv + 1);
  const int row = 2 * dv + 1;
  const int all = (2 * du + 1) * row;
  // The proof holds in whatever way the patch is run through. Multiplying row i by a power i of
  // some factor runs through it at another pace, and the factors are chosen so that the weights at
  // the two ends are about the same. On an arc the weight then changes with the square of its
  // length and no longer with the length, which keeps it out of the second derivatives.
  const int last = size - 1;
  const double pace_u = 1.0 + ((c[0].w + c[dv].w) / (c[last - dv].w + c[last].w) - 1.0) / du;
  const double pace_v = 1.0 + ((c[0].w + c[last - dv].w) / (c[dv].w + c[last].w) - 1.0) / dv;
  // The control points of X - p w and w, each times how often it counts in a product of two.
  Control a[(kMaxSurfaceDegree + 1) * (kMaxSurfaceDegree + 1)];
  double most = 0.0;  // the farthest control point, squared
  double least_w = 1e300;
  double most_w = 0.0;
  double step_u = 0.0;  // the largest steps of the weight
  double step_v = 0.0;
  double of_u = 1.0;
  double turn_u = 1.0;
  Control even[(kMaxSurfaceDegree + 1) * (kMaxSurfaceDegree + 1)];
  for (int i = 0; i <= du; ++i) {
    double of_v = 1.0;
    double turn_v = turn_u;
    for (int j = 0; j <= dv; ++j) {
      const int at = i * (dv + 1) + j;
      even[at] = times(turn_v, c[at]);
      turn_v *= pace_v;
      const Control& k = even[at];
      const Control q{k.x - p.x * k.w, k.y - p.y * k.w, k.z - p.z * k.w, k.w};
      most = std::max(most, (q.x * q.x + q.y * q.y + q.z * q.z) / (q.w * q.w));
      least_w = std::min(least_w, k.w);
      most_w = std::max(most_w, k.w);
      step_u = i > 0 ? std::max(step_u, std::fabs(k.w - even[at - dv - 1].w)) : step_u;
      step_v = j > 0 ? std::max(step_v, std::fabs(k.w - even[at - 1].w)) : step_v;
      a[at] = times(of_u * of_v, q);
      of_v = of_v * (dv - j) / (j + 1);
    }
    of_u = of_u * (du - i) / (i + 1);
    turn_u *= pace_u;
  }
  // The control values of |X - p w|^2 and w^2, polynomials of twice the degrees, still times how
  // often they count.
  double far[kWide * kWide];
  double weight[kWide * kWide];
  std::fill(far, far + all, 0.0);
  std::fill(weight, weight + all, 0.0);
  for (int m = 0; m < size; ++m) {
    const int first = m / (dv + 1) * row + m % (dv + 1);
    far[2 * first] += a[m].x * a[m].x + a[m].y * a[m].y + a[m].z * a[m].z;
    weight[2 * first] += a[m].w * a[m].w;
    const Control twice = times(2.0, a[m]);
    for (int i = m / (dv + 1), n = m + 1; n < size; ++i) {
      const int end = (i + 1) * (dv + 1);
      for (int at = first + i * row + n % (dv + 1); n < end; ++n, ++at) {
        far[at] += twice.x * a[n].x + twice.y * a[n].y + twice.z * a[n].z;
        weight[at] += twice.w * a[n].w;
      }
    }
  }
  // Every sum above is off by less than this share of `most` times its weight.
  const double share = 4.5e-16 * (size + 10);
  double least = 1e300;
  for (int k = 0; k < all; ++k) {
    least = std::min(least, far[k] / weight[k]);
  }
  lower = std::sqrt(std::max(0.0, least - share * most));
  if (!(du * step_u + dv * step_v < 0.49 * least_w)) {
    return false;
  }
  // h = |X - p w|^2 - (r w)^2, and the differences of its control values.
  double* h = far;
  of_u = 1.0;
  for (int i = 0, at = 0; i <= 2 * du; ++i) {
```
*… 62 more lines: [src/brep/patch_math.h:271-412](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_math.h:271)*
<!-- context:end -->

## Connections
- [[Control]] - `references` [EXTRACTED]
- [[Jet]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[patch_math.h]] - `contains` [EXTRACTED]
- [[times()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116