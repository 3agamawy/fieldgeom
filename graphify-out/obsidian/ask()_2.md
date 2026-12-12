---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 246"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_246
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:33)

```cpp
void ask(const eval::Evaluator& evaluator, std::span<const Vec3> points, bool gradient,
         double within, std::vector<eval::Sample>& out, std::uint64_t& asked) {
  out.resize(points.size());
  eval::EvalOptions how;
  how.gradient = gradient;
  how.within_mm = within;
  const std::size_t batch = std::max<std::size_t>(1, evaluator.batch());
  for (std::size_t at = 0; at < points.size(); at += batch) {
    const std::size_t count = std::min(batch, points.size() - at);
    evaluator.eval(points.subspan(at, count), how, std::span<eval::Sample>(out).subspan(at, count));
  }
  asked += points.size();
}
```
<!-- context:end -->

## Connections
- [[dot-batch()_4]] - `calls` [INFERRED]
- [[dot-eval()_3]] - `calls` [INFERRED]
- [[Evaluator]] - `references` [EXTRACTED]
- [[Sample_25]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[creases()]] - `calls` [EXTRACTED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[export_mesh()]] - `calls` [EXTRACTED]
- [[span_24]] - `references` [EXTRACTED]
- [[uint64_t_56]] - `references` [EXTRACTED]
- [[vector_130]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_246