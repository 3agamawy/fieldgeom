---
source_file: "src/compile/formula.cpp"
type: "code"
community: "Community 146"
location: "L191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_146
---

# .face()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula.cpp]] · [src/compile/formula.cpp:191](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula.cpp:191)

```cpp
  static std::uint32_t face(const int* axis, int i, int high) {
    return static_cast<std::uint32_t>(2 * axis[i] + high);
  }
```
<!-- context:end -->

## Connections
- [[dot-crossed()]] - `calls` [EXTRACTED]
- [[dot-deepen()]] - `calls` [EXTRACTED]
- [[dot-slot()]] - `calls` [EXTRACTED]
- [[Plates]] - `method` [EXTRACTED]
- [[uint32_t_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_146