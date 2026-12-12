---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L70"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# meet_flat()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:70](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:70)

```cpp
void meet_flat(const Outline& a, const Outline& b, std::vector<Flat>& out) {
  if (a.round && !b.round) {
    meet_flat(b, a, out);
    return;
  }
  if (!a.round && !b.round) {
    const double det = a.dp * b.dz - a.dz * b.dp;
    if (std::fabs(det) > kSame) {
      const double t = ((b.p - a.p) * b.dz - (b.z - a.z) * b.dp) / det;
      out.push_back({a.p + t * a.dp, a.z + t * a.dz});
    }
    return;
  }
  const double wp = b.p - a.p;
  const double wz = b.z - a.z;
  if (!a.round) {
    const double t = wp * a.dp + wz * a.dz;
    const Flat foot{a.p + t * a.dp, a.z + t * a.dz};
    const double h = hypot2(b.p - foot.p, b.z - foot.z);
    if (h > b.r + kTouch) return;
    if (h > b.r - kTouch) {
      out.push_back(foot);
      return;
    }
    const double s = std::sqrt(b.r * b.r - h * h);
    out.push_back({foot.p + s * a.dp, foot.z + s * a.dz});
    out.push_back({foot.p - s * a.dp, foot.z - s * a.dz});
    return;
  }
  const double d = hypot2(wp, wz);
  const double apart = std::fabs(a.r - b.r);
  if (d < kSame || d > a.r + b.r + kTouch || d < apart - kTouch) return;
  const double up = wp / d;
  const double uz = wz / d;
  if (d > a.r + b.r - kTouch || d < apart + kTouch) {
    const double r = d > a.r + b.r - kTouch || a.r > b.r ? a.r : -a.r;
    out.push_back({a.p + r * up, a.z + r * uz});
    return;
  }
  const double x = (d * d + a.r * a.r - b.r * b.r) / (2.0 * d);
  const double h = std::sqrt(std::max(0.0, a.r * a.r - x * x));
  out.push_back({a.p + x * up - h * uz, a.z + x * uz + h * up});
  out.push_back({a.p + x * up + h * uz, a.z + x * uz - h * up});
}
```
<!-- context:end -->

## Connections
- [[Flat]] - `references` [EXTRACTED]
- [[Outline]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[meet()_1]] - `calls` [EXTRACTED]
- [[meet_flat()]] - `calls` [EXTRACTED]
- [[vector_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20