---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 4"
location: "L11"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_4
---

# finite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:11](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:11)

```cpp
bool finite(const Interval& a) { return std::isfinite(a.lo()) && std::isfinite(a.hi()); }
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Interval]] - `references` [EXTRACTED]
- [[problem_of()]] - `calls` [EXTRACTED]
- [[profile.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_4