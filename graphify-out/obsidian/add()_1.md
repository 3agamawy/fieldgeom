---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 278"
location: "L65"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_278
---

# add()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:65](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:65)

```cpp
void add(std::string& key, double v) { key.append(reinterpret_cast<const char*>(&v), sizeof v); }
```
<!-- context:end -->

## Connections
- [[dot-meeting()]] - `calls` [EXTRACTED]
- [[dot-stretches()]] - `calls` [EXTRACTED]
- [[Carrier]] - `references` [EXTRACTED]
- [[Frame3]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[add()_1]] - `calls` [EXTRACTED]
- [[key_of()]] - `calls` [EXTRACTED]
- [[string_55]] - `references` [EXTRACTED]
- [[table.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_278