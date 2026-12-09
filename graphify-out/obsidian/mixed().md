---
source_file: "src/core/own_frame.cpp"
type: "code"
community: "Community 154"
location: "L41"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_154
---

# mixed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[own_frame.cpp]] · [src/core/own_frame.cpp:41](vscode://file/C:/Users/3agamawy/fieldgeom/src/core/own_frame.cpp:41)

```cpp
std::uint64_t mixed(std::uint64_t h, std::uint64_t v) {
  h = (h ^ v) * 0x9E3779B97F4A7C15ULL;
  return h ^ (h >> 29);
}
```
<!-- context:end -->

## Connections
- [[fingerprint()_2]] - `calls` [INFERRED]
- [[own_frame.cpp]] - `contains` [EXTRACTED]
- [[seen_from()]] - `calls` [INFERRED]
- [[uint64_t_15]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_154