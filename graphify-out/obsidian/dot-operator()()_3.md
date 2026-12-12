---
source_file: "src/view/witness.cpp"
type: "code"
community: "Community 14"
location: "L182"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_14
---

# .operator()()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[witness.cpp]] · [src/view/witness.cpp:182](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/witness.cpp:182)

```cpp
  std::size_t operator()(const Cell& c) const noexcept {
    constexpr std::uint64_t mix = 0x9E3779B97F4A7C15ULL;
    std::uint64_t h = static_cast<std::uint32_t>(c.i);
    h = (h * mix) ^ static_cast<std::uint32_t>(c.j);
    h = (h * mix) ^ static_cast<std::uint32_t>(c.k);
    return static_cast<std::size_t>((h * mix) >> 20);
  }
```
<!-- context:end -->

## Connections
- [[BlockHash]] - `method` [EXTRACTED]
- [[Cell_5]] - `references` [EXTRACTED]
- [[size_t_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_14