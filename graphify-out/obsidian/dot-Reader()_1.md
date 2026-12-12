---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# .Reader()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:94)

```cpp
  Reader(const brep::Model& model, std::uint32_t solid, const brep::FaceSet& set)
      : model_(model), set_(set) {
    const Box3& b = set.info().bounds;
    const double size = norm(b.hi - b.lo);
    tol_ = std::max(4.0 * set.info().tolerance, 1e-7 * (1.0 + (std::isfinite(size) ? size : 1.0)));
    if (solid < model.solids.size()) {
      for (const brep::Shell& shell : model.solids[solid].shells) {
        faces_.insert(faces_.end(), shell.faces.begin(), shell.faces.end());
      }
    }
    std::sort(faces_.begin(), faces_.end());
    faces_.erase(std::unique(faces_.begin(), faces_.end()), faces_.end());
  }
```
<!-- context:end -->

## Connections
- [[dot-end()]] - `calls` [EXTRACTED]
- [[FaceSet_11]] - `references` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Model_21]] - `references` [EXTRACTED]
- [[Reader_1]] - `method` [EXTRACTED]
- [[norm()_2]] - `calls` [INFERRED]
- [[recognise()]] - `calls` [EXTRACTED]
- [[uint32_t_45]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238