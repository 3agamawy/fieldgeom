---
source_file: "tests/data/layering/length/src/mesh/planted.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# mesh/planted.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/data/layering/length/src/mesh/planted.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/data/layering/length/src/mesh/planted.cpp) · 5 lines

Recent commits:

- 2026-12-11 · `0749edafe` · Linux: the build runs on GitHub and passes, with the engine's own length of (x, y)

Opening comment:

```cpp
// Planted for the layering check: the engine does not call the C library's length of (x, y),
// which is not the same bits on every computer. It calls hypot2 of fieldgeom/core/vec.h.
```

> [!abstract]- Full source (5 lines)
> ```cpp
> // Planted for the layering check: the engine does not call the C library's length of (x, y),
> // which is not the same bits on every computer. It calls hypot2 of fieldgeom/core/vec.h.
> #include <cmath>
>
> double planted(double x, double y) { return std::hypot(x, y); }
> ```
<!-- context:end -->

## Connections
- [[cmath]] - `imports` [EXTRACTED]
- [[planted()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225