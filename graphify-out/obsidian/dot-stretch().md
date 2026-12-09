---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L472"
tags:
  - graphify/code
  - graphify/INFERRED
  - community/Community_278
---

# .stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:472](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:472)

```cpp
  void stretch(std::uint32_t n, double t0, double t1, std::uint32_t c0, std::uint32_t c1) {
    const Curve& k = curves_[n];
    // The place on the stretch that is farthest from every other surface.
    double clear = -1.0;
    double at = t0;
    for (const double u : {0.5, 0.31, 0.69, 0.17, 0.83, 0.07, 0.93}) {
      const double t = t0 + u * (t1 - t0);
      const Vec3 p = k.at(t);
      double least = 10.0;
      for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
        if (std::binary_search(k.on.begin(), k.on.end(), c)) continue;
        const double v = std::fabs(value(carriers_[c], p));
        if (v < least && matters(c, p, v)) least = v;
      }
      if (least > clear) {
        clear = least;
        at = t;
      }
    }
    Vec3 q = k.at(at);
    const Vec3 along = unit(k.along(at));
    std::vector<std::uint32_t> here;
    double s = std::min({0.2 * clear, 0.02 * k.radius(), 0.2, 0.2 * (t1 - t0) * k.speed()});
    for (const std::uint32_t c : k.on) {
      if (!matters(c, q, s)) continue;
      here.push_back(c);
      s = std::min(s, 0.02 * roundness(carriers_[c], q));
    }
    if (here.size() < 2) return;
    if (k.kind == CurveKind::BSpline) {  // from the fitted curve onto the surfaces themselves
      for (int i = 0; i < 4; ++i) {
        for (const std::uint32_t c : here) {
          q = q - value(carriers_[c], q) * normal(carriers_[c], q);
        }
      }
    }
    if (s < 1e-7) {
      // Too small to look around in. It matters only if there is material on one side of it.
      throw Refused{"surfaces come too close to each other near " + place(q)};
    }
    const Frame3 f = frame_about(q, along);
    const auto dir = [&](double a) { return std::cos(a) * f.x + std::sin(a) * f.y; };
    struct Sheet {
      double angle;
      std::uint32_t carrier;
    };
    // Each surface leaves the curve to two sides. The angles are taken at the distance s, not at
    // the curve itself, so that a surface and another that only touches it come apart.
    std::vector<Sheet> sheets;
    for (const std::uint32_t c : here) {
      const Vec3 normal_here = normal(carriers_[c], q);
      const Vec3 d = cross(along, normal_here);
      for (const double way : {1.0, -1.0}) {
        const double middle = std::atan2(way * dot(d, f.y), way * dot(d, f.x));
        double lo = middle - 0.5;
        double hi = middle + 0.5;
        const bool up = value(carriers_[c], q + s * dir(lo)) > 0.0;
        if (up == (value(carriers_[c], q + s * dir(hi)) > 0.0)) {
          throw Refused{"a surface bends too sharply near " + place(q)};
        }
        for (int i = 0; i < 60; ++i) {
          const double m = 0.5 * (lo + hi);
          ((value(carriers_[c], q + s * dir(m)) > 0.0) == up ? lo : hi) = m;
        }
        double angle = 0.5 * (lo + hi);
        if (angle < 0.0) angle += kTurn;
        if (angle >= kTurn) angle -= kTurn;
        sheets.push_back({angle, c});
      }
    }
    std::sort(sheets.begin(), sheets.end(), [](const Sheet& a, const Sheet& b) {
      return std::tie(a.angle, a.carrier) < std::tie(b.angle, b.carrier);
    });
    const std::size_t count = sheets.size();
    std::vector<char> solid(count);  // between sheet i and the next one
    for (std::size_t i = 0; i < count; ++i) {
      const double next = i + 1 < count ? sheets[i + 1].angle : sheets[0].angle + kTurn;
      solid[i] = inside(q + s * dir(0.5 * (sheets[i].angle + next))) ? 1 : 0;
    }
    // Each stretch of material around the curve ends at two sheets. When they are the two halves
```
*… 25 more lines: [src/boundary/table.cpp:472-576](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:472)*
<!-- context:end -->

## Connections
- [[dot-along()]] - `calls` [INFERRED]
- [[dot-at()]] - `calls` [INFERRED]
- [[dot-inside()_1]] - `calls` [EXTRACTED]
- [[dot-matters()]] - `calls` [EXTRACTED]
- [[dot-radius()]] - `calls` [INFERRED]
- [[dot-speed()]] - `calls` [INFERRED]
- [[dot-stretches()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[frame_about()]] - `calls` [INFERRED]
- [[normal()]] - `calls` [INFERRED]
- [[place()_3]] - `calls` [INFERRED]
- [[roundness()]] - `calls` [INFERRED]
- [[uint32_t_37]] - `references` [EXTRACTED]
- [[unit()_7]] - `calls` [INFERRED]
- [[value()_1]] - `calls` [INFERRED]

#graphify/code #graphify/INFERRED #community/Community_278