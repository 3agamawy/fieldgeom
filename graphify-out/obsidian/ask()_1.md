---
source_file: "src/dfm/dfm.cpp"
type: "code"
community: "Community 211"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# ask()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[dfm.cpp]] · [src/dfm/dfm.cpp:18](vscode://file/C:/Users/3agamawy/fieldgeom/src/dfm/dfm.cpp:18)

```cpp
void ask(const eval::Evaluator& evaluator, std::span<const Vec3> points, bool gradient,
         std::vector<eval::Sample>& out, std::uint64_t& asked) {
  out.resize(points.size());
  eval::EvalOptions how;
  how.gradient = gradient;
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
- [[Sample_16]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[clearance()]] - `calls` [EXTRACTED]
- [[dfm.cpp]] - `contains` [EXTRACTED]
- [[follow()_1]] - `calls` [EXTRACTED]
- [[reach()]] - `calls` [EXTRACTED]
- [[span_16]] - `references` [EXTRACTED]
- [[thin_walls()]] - `calls` [EXTRACTED]
- [[uint64_t_26]] - `references` [EXTRACTED]
- [[vector_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211