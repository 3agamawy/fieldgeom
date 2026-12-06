---
source_file: "src/feature/check.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L205"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# .Checker()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:205](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:205)

```cpp
  Checker(const graph::Shape& shape, const compile::Program* program, const CheckOptions& options)
      : shape_(shape), program_(program), options_(options) {
    if (program_ != nullptr) {
      for (std::uint32_t i = 0; i < program_->leaves.size(); ++i) {
        leaves_[program_->leaves[i].source.v].push_back(i);
      }
    }
  }
```
<!-- context:end -->

## Connections
- [[CheckOptions]] - `references` [EXTRACTED]
- [[Checker]] - `method` [EXTRACTED]
- [[Program]] - `references` [EXTRACTED]
- [[Shape_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders