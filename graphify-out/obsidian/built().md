---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 307"
location: "L361"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_307
---

# built()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:361](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:361)

```cpp
Built built(brep::Model m) {
  Built b;
  b.model = std::move(m);
  fg::Diagnostics found;
  const brep::ModelCheck check = brep::check(b.model, -1.0, found);
  const double gap = check.solids.empty() ? 0.0 : check.solids[0].measured_tolerance;
  fg::Diagnostics about;
  b.set = brep::FaceSet::build(b.model, 0, gap, about);
  return b;
}
```
<!-- context:end -->

## Connections
- [[Built]] - `references` [EXTRACTED]
- [[Model_26]] - `references` [EXTRACTED]
- [[TEST()_23]] - `calls` [EXTRACTED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_307