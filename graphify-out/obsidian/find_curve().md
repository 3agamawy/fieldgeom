---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Reader Test Helpers"
location: "L480"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Test_Helpers
---

# find_curve()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:480](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:480)

```cpp
Found find_curve(const fg::io::ImportResult& r, std::uint64_t id) {
  Found f;
  if (r.parts.size() != 1) return f;
  f.model = &r.parts[0].model;
  for (std::size_t i = 0; i < f.model->curves.size(); ++i) {
    if (f.model->curves[i].source.entity_id != id) continue;
    f.curve = &f.model->curves[i];
    for (const fg::brep::Edge& e : f.model->edges) {
      if (e.curve == i) f.edge = &e;
    }
  }
  return f;
}
```
<!-- context:end -->

## Connections
- [[Found]] - `references` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[uint64_t_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Test_Helpers