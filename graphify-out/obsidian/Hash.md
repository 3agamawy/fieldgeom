---
source_file: "src/mesh/surface.cpp"
type: "code"
community: "Community 263"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_263
---

# Hash

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[surface.cpp]] · [src/mesh/surface.cpp:124](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/surface.cpp:124)

```cpp
  struct Hash {
    std::size_t operator()(const Vec3& p) const {
      std::uint64_t bits[3];
      std::memcpy(bits, &p, sizeof bits);
      std::uint64_t h = 0x9e3779b97f4a7c15ULL;
      for (const std::uint64_t b : bits) {
        h = (h ^ b) * 0xff51afd7ed558ccdULL;
        h ^= h >> 32;
      }
      return static_cast<std::size_t>(h);
    }
  };
```
<!-- context:end -->

## Connections
- [[dot-operator()()_1]] - `method` [EXTRACTED]
- [[Field]] - `contains` [EXTRACTED]
- [[Memory_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_263