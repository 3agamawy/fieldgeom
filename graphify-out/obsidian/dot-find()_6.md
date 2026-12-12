---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 293"
location: "L94"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_293
---

# .find()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:94](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:94)

```cpp
  // What is in a plate is marked as used.
  std::vector<Plate> find() {
    std::vector<Plate> found;
    for (std::size_t i = 0; i < group_.size(); ++i) {
      for (int up = 0; up < 3 && is(i, 2); ++up) {
        for (std::size_t j = i + 1; j <= group_.size() && is(i, 2); ++j) {
          Plate p{{}, std::vector<Formula::From>(18)};
          if (j < group_.size() ? crossed(i, j, up, p) : slot(i, up, p)) {
            found.push_back(std::move(p));
          }
        }
      }
    }
    for (Plate& p : found) {
      if (p.shape.round == 0.0) deepen(p, found);
    }
    std::erase_if(found, [](const Plate& p) { return p.faces.empty(); });
    for (std::size_t i = 0; i < group_.size(); ++i) {  // a round one
      if (is(i, 3)) {
        Plate p{group_[i].shape, std::vector<Formula::From>(18)};
        p.shape.kind = f::kPlate;
        p.shape.k[2] = p.shape.k[1];
        p.shape.k[3] = p.shape.k[0];
        p.shape.k[0] = p.shape.k[1] = 0.0;
        for (std::uint32_t k = 0; k < 10; ++k) p.faces[k] = {group_[i].leaf, k < 2 ? k + 1 : 0};
        group_[i].used = true;
        if (deepen(p, found)) {
          found.push_back(std::move(p));
        } else {
          group_[i].used = false;
        }
      }
    }
    return found;
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[dot-is()_1]] - `calls` [EXTRACTED]
- [[dot-slot()]] - `calls` [EXTRACTED]
- [[Plate]] - `references` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[vector_95]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_293