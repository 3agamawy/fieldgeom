---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L99"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# .project()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:99](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:99)

```cpp
  // Moves every point onto the surface, as far as the field leads it there.
  void project(std::vector<Vec3>& points, int steps) {
    for (int step = 0; step < steps; ++step) {
      const std::vector<eval::Sample> s = ask(points, eval::Certify::None);
      for (std::size_t i = 0; i < points.size(); ++i) {
        if (std::isfinite(s[i].value)) points[i] = points[i] - s[i].value * s[i].gradient;
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-ask()]] - `calls` [EXTRACTED]
- [[Field]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[vector_107]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263