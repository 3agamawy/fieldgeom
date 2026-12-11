---
source_file: "tests/data/layering/angles/src/prim/planted.cpp"
type: "code"
community: "Community 225"
location: "L1"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_225
---

# prim/planted.cpp

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [tests/data/layering/angles/src/prim/planted.cpp](vscode://file/C:/Users/3agamawy/fieldgeom/tests/data/layering/angles/src/prim/planted.cpp) · 6 lines

Recent commits:

- 2026-12-11 · `1777200ea` · Phase 1 up to Gate 1: steps 1 to 7, shapes in Python, viewer sizes, five planned steps

Opening comment:

```cpp
// A planted fault for the build check (tools/check_layering.cmake; docs/specs/STEPS_1_TO_7.md,
// mark 75): this file asks for an angle about an axis, which has a seam where it jumps from pi to
// minus pi. No module that answers a point may do that. It is never compiled.
```

> [!abstract]- Full source (6 lines)
> ```cpp
> // A planted fault for the build check (tools/check_layering.cmake; docs/specs/STEPS_1_TO_7.md,
> // mark 75): this file asks for an angle about an axis, which has a seam where it jumps from pi to
> // minus pi. No module that answers a point may do that. It is never compiled.
> #include <cmath>
>
> double around(double x, double y) { return std::atan2(y, x); }
> ```
<!-- context:end -->

## Connections
- [[around()]] - `contains` [EXTRACTED]
- [[cmath]] - `imports` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_225