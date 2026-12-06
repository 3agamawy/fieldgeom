---
source_file: "src/step/reader_assembly.cpp"
type: "code"
community: "Expected Part Data"
location: "L22"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Part_Data
---

# pair_key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[reader_assembly.cpp]] · [src/step/reader_assembly.cpp:22](vscode://file/C:/Users/3agamawy/fieldgeom/src/step/reader_assembly.cpp:22)

```cpp
std::uint64_t pair_key(std::uint32_t parent, std::uint32_t child) {
  return (static_cast<std::uint64_t>(parent) << 32) | child;
}
```
<!-- context:end -->

## Connections
- [[dot-read_structure()]] - `calls` [EXTRACTED]
- [[reader_assembly.cpp]] - `contains` [EXTRACTED]
- [[uint32_t_30]] - `references` [EXTRACTED]
- [[uint64_t_23]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Part_Data