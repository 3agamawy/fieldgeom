---
source_file: "src/sweep/profile.cpp"
type: "code"
community: "Community 40"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_40
---

# extent_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[profile.cpp]] · [src/sweep/profile.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/src/sweep/profile.cpp:119)

```cpp
Extent extent_of(const Profile& tool) {
  Extent e;
  for (std::size_t i = 0; i < tool.stages.size(); ++i) {
    const Stage& s = tool.stages[i];
    e.radius = i == 0 ? s.radius.hi() : std::max(e.radius, s.radius.hi());
    e.bottom = i == 0 ? s.bottom.lo() : std::min(e.bottom, s.bottom.lo());
    e.top = i == 0 ? s.top.hi() : std::max(e.top, s.top.hi());
  }
  return e;
}
```
<!-- context:end -->

## Connections
- [[dot-hi()]] - `calls` [INFERRED]
- [[dot-lo()]] - `calls` [INFERRED]
- [[Extent_2]] - `references` [EXTRACTED]
- [[Profile_7]] - `references` [EXTRACTED]
- [[Sweptmake()]] - `calls` [INFERRED]
- [[profile.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_40