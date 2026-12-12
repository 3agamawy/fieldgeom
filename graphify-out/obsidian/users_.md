---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 238"
location: "L562"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_238
---

# users_

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:562](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:562)

```cpp
  std::vector<Wall> walls_;                                    // in the order of their lowest face
  std::map<std::uint32_t, std::uint32_t> wall_of_;             // face -> wall
  std::map<std::uint32_t, std::vector<std::uint32_t>> users_;  // edge -> the faces that use it
```
<!-- context:end -->

## Connections
- [[Reader_1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_238