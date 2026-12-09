---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L364"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .keep()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:364](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:364)

```cpp
  void keep(Curve k, std::uint32_t a, std::uint32_t b,
            std::map<std::vector<std::uint32_t>, std::vector<std::uint32_t>>& known) {
    const bool fitted = k.kind == CurveKind::BSpline;
    std::array<Vec3, 5> at;
    for (std::size_t i = 0; i < at.size(); ++i) {
      at[i] = k.at(k.lo + (k.hi - k.lo) * (0.0913 + 0.2 * static_cast<double>(i)));
    }
    for (std::uint32_t c = 0; c < carriers_.size(); ++c) {
      double off = 0.0;
      for (const Vec3& p : at) off = std::max(off, std::fabs(value(carriers_[c], p)));
      if (c == a || c == b || off < (fitted ? 3.0 * kFit : 1e-7)) k.on.push_back(c);
    }
    std::vector<std::uint32_t>& others = known[k.on];
    for (const std::uint32_t o : others) {
      Curve& old = curves_[o];
      if (old.kind != k.kind) continue;
      if (k.kind == CurveKind::Line) {
        const double t0 = dot(k.at(k.lo) - old.f.origin, old.f.x);
        const double t1 = dot(k.at(k.hi) - old.f.origin, old.f.x);
        if (norm(old.at(t0) - k.at(k.lo)) > 1e-6 || norm(old.at(t1) - k.at(k.hi)) > 1e-6) continue;
        old.lo = std::min({old.lo, t0, t1});
        old.hi = std::max({old.hi, t0, t1});
        return;
      }
      if (!fitted && norm(old.f.origin - k.f.origin) < 1e-6 && std::fabs(old.a - k.a) < 1e-6 &&
          std::fabs(old.b - k.b) < 1e-6 && norm(cross(old.f.z, k.f.z)) < 1e-6 &&
          (k.kind == CurveKind::Circle || norm(cross(old.f.x, k.f.x)) < 1e-6)) {
        return;
      }
    }
    others.push_back(static_cast<std::uint32_t>(curves_.size()));
    curves_.push_back(std::move(k));
  }
```
<!-- context:end -->

## Connections
- [[dot-at()]] - `calls` [INFERRED]
- [[dot-curves()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[Curve_10]] - `references` [EXTRACTED]
- [[map_5]] - `references` [EXTRACTED]
- [[uint32_t_36]] - `references` [EXTRACTED]
- [[value()_1]] - `calls` [INFERRED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20