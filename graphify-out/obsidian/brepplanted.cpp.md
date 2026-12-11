---
source_file: "tests/data/layering/rounding/src/brep/planted.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# brep/planted.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/data/layering/rounding/src/brep/planted.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/data/layering/rounding/src/brep/planted.cpp) · 6 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// A planted fault for the build check (tools/check_layering.cmake; docs/specs/STEPS_1_TO_7.md,
// mark 70): this file steps a float outward by itself, which only fieldgeom/core/interval_math.h
// may do. It is never compiled.
```

> [!abstract]- Full source (6 lines)
> ```cpp
> // A planted fault for the build check (tools/check_layering.cmake; docs/specs/STEPS_1_TO_7.md,
> // mark 70): this file steps a float outward by itself, which only fieldgeom/core/interval_math.h
> // may do. It is never compiled.
> #include <cmath>
>
> double wider(double x) { return std::nextafter(x, 1e300); }
> ```
<!-- context:end -->

## Connections
- [[cmath]] - `imports` [EXTRACTED]
- [[wider()]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225