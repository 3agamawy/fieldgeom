---
source_file: "src/scan/compare.cpp"
type: "code"
community: "Community 396"
location: "L155"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_396
---

# .key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compare.cpp]] · [src/scan/compare.cpp:155](vscode://file/C:/Users/3agamawy/fieldgeom/src/scan/compare.cpp:155)

```cpp
  static std::uint64_t key(std::int64_t i, std::int64_t j, std::int64_t k) {
    const auto part = [](std::int64_t v) {
      return static_cast<std::uint64_t>(v + (std::int64_t{1} << 20)) &
             ((std::uint64_t{1} << 21) - 1);
    };
    return (part(i) << 42) | (part(j) << 21) | part(k);
  }
```
<!-- context:end -->

## Connections
- [[dot-Grid()]] - `calls` [EXTRACTED]
- [[dot-reaches()]] - `calls` [EXTRACTED]
- [[Grid]] - `method` [EXTRACTED]
- [[int64_t_7]] - `references` [EXTRACTED]
- [[uint64_t_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_396