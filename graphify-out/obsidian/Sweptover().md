---
source_file: "src/sweep/sweep.cpp"
type: "code"
community: "Community 4"
location: "L386"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# Swept::over()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::sweep::Swept::over` · in [[sweep.cpp]] · [src/sweep/sweep.cpp:386](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/sweep.cpp:386)

```cpp
SweptRange Swept::over(const IVec3& box, bool cull) const {
  SweptRange out;
  out.value = plain(box, cull, true).value;
  // The value at the middle, give or take the way to the farthest point of the box: the field
  // changes by at most 1 per mm.
  const double reach = rad(box);
  if (std::isfinite(reach)) {
    const Interval around = plain(IVec3(box.mid()), cull, false).value + Interval(-reach, reach);
    out.value = Interval(
        std::max(out.value.lo(), around.lo()),
        std::max(std::max(out.value.lo(), around.lo()), std::min(out.value.hi(), around.hi())));
  }
  out.upper_ok = true;
  out.lower_ok = out.value.lo() > 0.0;
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[dot-mid()]] - `calls` [INFERRED]
- [[IVec3]] - `references` [EXTRACTED]
- [[Swept]] - `method` [EXTRACTED]
- [[SweptRange]] - `references` [EXTRACTED]
- [[sweep.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4