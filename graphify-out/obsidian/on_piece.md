---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L44"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# on_piece

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:44](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:44)

```cpp
  // After each piece of a question: how many of its new points have their answers.
  std::function<void(std::size_t done, std::size_t of)> on_piece;
```
<!-- context:end -->

## Connections
- [[dot-ask()]] - `calls` [EXTRACTED]
- [[Field]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263