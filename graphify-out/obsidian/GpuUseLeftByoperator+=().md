---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 241"
location: "L51"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_241
---

# GpuUse::LeftBy::operator+=()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:51](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:51)

```cpp
GpuUse::LeftBy& GpuUse::LeftBy::operator+=(const LeftBy& other) {
  return each(*this, other, [](std::uint64_t x, std::uint64_t y) { return x + y; });
}
```
<!-- context:end -->

## Connections
- [[LeftBy]] - `references` [EXTRACTED]
- [[each()]] - `calls` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_241