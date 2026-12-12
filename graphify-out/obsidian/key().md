---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 404"
location: "L23"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_404
---

# key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:23](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:23)

```cpp
std::uint64_t key(std::int32_t i, std::int32_t j, std::int32_t k) {
  const auto part = [](std::int32_t v) {
    return static_cast<std::uint64_t>(static_cast<std::int64_t>(v) + kShift) & 0x1fffffULL;
  };
  return (part(i) << 42) | (part(j) << 21) | part(k);
}
```
<!-- context:end -->

## Connections
- [[export.cpp]] - `contains` [EXTRACTED]
- [[export_mesh()]] - `calls` [EXTRACTED]
- [[int32_t_5]] - `references` [EXTRACTED]
- [[uint64_t_56]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_404