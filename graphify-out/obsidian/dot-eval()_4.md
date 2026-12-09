---
source_file: "src/mesh/faces.cpp"
type: "code"
community: "Community 145"
location: "L128"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[faces.cpp]] · [src/mesh/faces.cpp:128](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/faces.cpp:128)

```cpp
  std::vector<eval::Sample> eval(const std::vector<Vec3>& points) const {
    std::vector<eval::Sample> out(points.size());
    eval::EvalOptions options;
    options.within_mm = s_.tolerance;
    const std::size_t batch = std::max<std::size_t>(evaluator_.batch(), 1);
    for (std::size_t i = 0; i < points.size() && !job_.cancelled(); i += batch) {
      const std::size_t n = std::min(batch, points.size() - i);
      evaluator_.eval(std::span(points).subspan(i, n), options, std::span(out).subspan(i, n));
    }
    return out;
  }
```
<!-- context:end -->

## Connections
- [[dot-run()_8]] - `calls` [EXTRACTED]
- [[Cutter]] - `method` [EXTRACTED]
- [[Sample_11]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[vector_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145