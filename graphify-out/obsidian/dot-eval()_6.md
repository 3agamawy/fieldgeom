---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 221"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_221
---

# .eval()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:90](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:90)

```cpp
  void eval(std::span<const Vec3> points, const eval::EvalOptions& options,
            std::span<eval::Sample> out) const override {
    formula_->eval(points, options, out);
    std::vector<std::size_t> open;
    std::vector<Vec3> at;
    for (std::size_t k = 0; k < points.size(); ++k) {
      if (out[k].status == eval::Status::Certified) continue;
      open.push_back(k);
      at.push_back(points[k]);
    }
    if (open.empty() || !known()) return;
    std::vector<eval::Sample> answers(open.size());
    faces_->eval(at, options, answers);
    for (std::size_t k = 0; k < open.size(); ++k) {
      if (answers[k].status == eval::Status::Certified) out[open[k]] = answers[k];
    }
  }
```
<!-- context:end -->

## Connections
- [[dot-known()_2]] - `calls` [EXTRACTED]
- [[DesignEvaluator]] - `method` [EXTRACTED]
- [[EvalOptions]] - `references` [EXTRACTED]
- [[Sample_15]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[span_16]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_221