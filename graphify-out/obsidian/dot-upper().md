---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L114"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# .upper()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:114](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:114)

```cpp
  // For every point an upper bound of its distance to the true surface. Where the engine
  // certifies the distance it is that. Elsewhere the field is a lower bound only, so the point is
  // led towards the surface, and the way there is added. On an edge, and where two faces
  // coincide, no distance is certified at all. But a point that is certainly inside and one that
  // is certainly outside, both within `step_mm`, have the surface between them. Infinite: none of
  // this gave a bound.
  std::vector<double> upper(std::span<const Vec3> points, double step_mm) {
    std::vector<double> out(points.size(), kInf);
    std::vector<Vec3> at(points.begin(), points.end());
    std::vector<std::size_t> open(points.size());
    for (std::size_t i = 0; i < open.size(); ++i) open[i] = i;
    for (int step = 0; step < 4 && !open.empty(); ++step) {
      std::vector<Vec3> now;
      for (const std::size_t i : open) now.push_back(at[i]);
      const std::vector<eval::Sample> s = ask(now, eval::Certify::Witness);
      std::vector<std::size_t> left;
      for (std::size_t k = 0; k < open.size(); ++k) {
        const std::size_t i = open[k];
        if (s[k].status == eval::Status::Certified) {
          out[i] = norm(at[i] - points[i]) + std::abs(s[k].value) + s[k].error_bound;
        } else if (std::isfinite(s[k].value)) {
          at[i] = at[i] - s[k].value * s[k].gradient;
          left.push_back(i);
        }
      }
      open = std::move(left);
    }
    // Eight directions that no plane of a usual part holds.
    const double len = std::sqrt(0.53 * 0.53 + 0.57 * 0.57 + 0.63 * 0.63) * (1.0 + 1e-12);
    const double a = 0.53 * step_mm / len;
    const double b = 0.57 * step_mm / len;
    const double c = 0.63 * step_mm / len;
    std::vector<Vec3> around;
    for (const std::size_t i : open) {
      for (int k = 0; k < 8; ++k) {
        around.push_back(at[i] +
                         Vec3{(k & 1) != 0 ? a : -a, (k & 2) != 0 ? b : -b, (k & 4) != 0 ? c : -c});
      }
    }
    const std::vector<eval::Sample> s = ask(around, eval::Certify::None);
    for (std::size_t n = 0; n < open.size(); ++n) {
      bool inside = false;
      bool outside = false;
      for (std::size_t k = 8 * n; k < 8 * n + 8; ++k) {
        inside = inside || s[k].value < -s[k].error_bound;
        outside = outside || s[k].value > s[k].error_bound;
      }
      if (inside && outside) out[open[n]] = norm(at[open[n]] - points[open[n]]) + step_mm;
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-ask()]] - `calls` [EXTRACTED]
- [[Field]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[span_25]] - `references` [EXTRACTED]
- [[vector_107]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263