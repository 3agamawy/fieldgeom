---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 20"
location: "L737"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# crossings()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:737](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:737)

```cpp
void crossings(const Curve& k, double lo, double hi, const Carrier& c, std::vector<Split>& out) {
  const double speed = k.speed();
  const double ends = 1e-8 / speed;
  const double touch = k.kind == CurveKind::BSpline ? 3.0 * kFit : kTouch;
  const std::size_t first = out.size();
  const auto g = [&](double t) { return value(c, k.at(t)); };
  const auto add = [&](double t) {
    if (t < lo - ends || t > hi + ends) return;
    const Vec3 d = k.along(t);
    out.push_back(
        {std::clamp(t, lo, hi), std::fabs(dot(normal(c, k.at(t)), d)) / std::max(norm(d), 1e-300)});
  };
  if (k.kind == CurveKind::Line && c.kind == SurfaceKind::Plane) {
    const double slope = dot(k.f.x, c.f.z);
    if (std::fabs(slope) > kSame) add(-value(c, k.f.origin) / slope);
    return;
  }
  // On a short stretch the value is a parabola to within very little.
  const auto local = [&](double t0, double t1) {
    const double m = 0.5 * (t0 + t1);
    const double h = 0.5 * (t1 - t0);
    const double g0 = g(t0);
    const double g1 = g(m);
    const double g2 = g(t1);
    const double qa = 0.5 * (g0 + g2) - g1;
    const double qb = 0.5 * (g2 - g0);
    if (std::fabs(qa) > 1e-13) {
      // The turning point, made sharper on a tenth of the stretch.
      double t = m - h * std::clamp(qb / (2.0 * qa), -2.0, 2.0);
      for (const double part : {0.1, 0.03}) {
        const double e = part * h;
        const double a0 = g(t - e);
        const double a1 = g(t);
        const double a2 = g(t + e);
        const double bend = a0 + a2 - 2.0 * a1;
        if (std::fabs(bend) > 1e-15) t -= e * std::clamp(0.5 * (a2 - a0) / bend, -2.0, 2.0);
      }
      if (std::fabs(g(t)) <= touch && std::fabs(t - m) <= 2.0 * h) return;  // it only touches
    }
    const double disc = qb * qb - 4.0 * qa * g1;
    if (disc < 0.0) return;
    const double q = -0.5 * (qb + (qb < 0.0 ? -1.0 : 1.0) * std::sqrt(disc));
    const double guess[2] = {std::fabs(qa) > 1e-300 ? q / qa : 9.0,
                             std::fabs(q) > 1e-300 ? g1 / q : 9.0};
    for (const double s : guess) {
      if (!(std::fabs(s) <= 1.2)) continue;
      double t = m + s * h;
      for (int i = 0; i < 12; ++i) {
        const double slope = dot(normal(c, k.at(t)), k.along(t));
        if (std::fabs(slope) < 1e-14) break;
        const double step = std::clamp(g(t) / slope, -h, h);
        t -= step;
        if (std::fabs(step) * speed < 1e-14) break;
      }
      if (t >= t0 - 0.01 * h && t <= t1 + 0.01 * h && std::fabs(g(t)) < 1e-9) add(t);
    }
  };
  const auto search = [&](const auto& self, double t0, double t1, int depth) -> void {
    const double m = 0.5 * (t0 + t1);
    const Vec3 p = k.at(m);
    const double reach = 0.5 * speed * (t1 - t0);
    if (std::fabs(value(c, p)) > reach + 1e-7) return;
    if (2.0 * reach <= 0.1 * std::min(k.radius(), roundness(c, p)) || depth > 44) {
      local(t0, t1);
      return;
    }
    self(self, t0, m, depth + 1);
    self(self, m, t1, depth + 1);
  };
  // A fitted curve is searched piece by piece.
  const int parts = k.kind == CurveKind::BSpline
                        ? std::max(1, static_cast<int>(std::ceil(hi) - std::floor(lo)))
                        : (k.kind == CurveKind::Line ? 1 : 3);
  for (int i = 0; i < parts; ++i) {
    const double t0 = k.kind == CurveKind::BSpline ? std::max(lo, std::floor(lo) + i)
                                                   : lo + (hi - lo) * i / parts;
    const double t1 = k.kind == CurveKind::BSpline ? std::min(hi, std::floor(lo) + i + 1.0)
                                                   : lo + (hi - lo) * (i + 1) / parts;
    if (t1 > t0) search(search, t0, t1, 0);
  }
```
*… 14 more lines: [src/boundary/curves.cpp:737-830](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:737)*
<!-- context:end -->

## Connections
- [[dot-along()]] - `calls` [INFERRED]
- [[dot-at()_1]] - `calls` [INFERRED]
- [[dot-radius()]] - `calls` [INFERRED]
- [[dot-speed()]] - `calls` [INFERRED]
- [[dot-split()_1]] - `calls` [INFERRED]
- [[dot-stretches()]] - `calls` [INFERRED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Curve_10]] - `references` [EXTRACTED]
- [[Split]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[followed()]] - `calls` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[normal()]] - `calls` [EXTRACTED]
- [[roundness()]] - `calls` [EXTRACTED]
- [[value()]] - `calls` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20