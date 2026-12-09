---
source_file: "src/brep/bricks_build.cpp"
type: "code"
community: "Community 157"
location: "L601"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_157
---

# .error()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[bricks_build.cpp]] · [src/brep/bricks_build.cpp:601](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/bricks_build.cpp:601)

```cpp
  // What the arithmetic may be off with numbers as large as `size`: 32 roundings of them.
  template <class R>
  R error(double size) const {
    const double step = sizeof(R) == 4 ? 0x1p-24 : 0x1p-53;
    return static_cast<R>(32.0 * step * (size + 2.0 * t_.plan.half) +
                          (sizeof(R) == 4 ? t_.plan.eps : 0.0));
  }
```
<!-- context:end -->

## Connections
- [[dot-for_float32()]] - `calls` [EXTRACTED]
- [[Filler]] - `method` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_157