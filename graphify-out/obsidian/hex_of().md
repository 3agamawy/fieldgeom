---
source_file: "src/graph/shape.cpp"
type: "code"
community: "Community 121"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_121
---

# hex_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape.cpp]] · [src/graph/shape.cpp:18](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/shape.cpp:18)

```cpp
std::string hex_of(const ResourceId& id) {
  std::string out;
  for (const std::uint8_t byte : id.hash) {
    out += kHex[byte >> 4];
    out += kHex[byte & 15];
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[ResourceId]] - `references` [EXTRACTED]
- [[shape.cpp]] - `contains` [EXTRACTED]
- [[string_33]] - `references` [EXTRACTED]
- [[to_json()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_121