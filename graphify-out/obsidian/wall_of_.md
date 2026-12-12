---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L561"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# wall_of_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:561](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:561)

```cpp
  std::vector<std::uint32_t> faces_;                           // of the solid, increasing
  std::vector<Wall> walls_;                                    // in the order of their lowest face
  std::map<std::uint32_t, std::uint32_t> wall_of_;             // face -> wall
```
<!-- context:end -->

## Connections
- [[Reader_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238