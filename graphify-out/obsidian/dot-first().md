---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Expected Geometry Data"
location: "L724"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Geometry_Data
---

# .first()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:724](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:724)

```cpp
  // The number given to an item when it was first met. True when this is that first time.
  bool first(std::vector<std::uint32_t>& numbers, std::uint32_t& next, std::uint32_t index) {
    if (numbers.size() <= index) {
      numbers.resize(static_cast<std::size_t>(index) + 1, kNoIndex);
    }
    const bool fresh = numbers[index] == kNoIndex;
    if (fresh) {
      numbers[index] = next++;
    }
    u32(numbers[index]);
    flag(fresh);
    return fresh;
  }
```
<!-- context:end -->

## Connections
- [[dot-edge()_2]] - `calls` [EXTRACTED]
- [[dot-flag()_2]] - `calls` [EXTRACTED]
- [[dot-u32()]] - `calls` [EXTRACTED]
- [[dot-vertex()_1]] - `calls` [EXTRACTED]
- [[Dump]] - `method` [EXTRACTED]
- [[uint32_t_2]] - `references` [EXTRACTED]
- [[vector_5]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Geometry_Data