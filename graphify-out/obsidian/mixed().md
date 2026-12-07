---
source_file: "src/brep/fingerprint.cpp"
type: "code"
community: "Community 41"
location: "L287"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_41
---

# mixed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepfingerprint.cpp]] · [src/brep/fingerprint.cpp:287](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/fingerprint.cpp:287)

```cpp
std::uint64_t mixed(std::uint64_t h, std::uint64_t v) {
  h = (h ^ v) * 0x9E3779B97F4A7C15ULL;
  return h ^ (h >> 29);
}
```
<!-- context:end -->

## Connections
- [[brepfingerprint.cpp]] - `contains` [EXTRACTED]
- [[own_frame()]] - `calls` [EXTRACTED]
- [[uint64_t_20]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_41