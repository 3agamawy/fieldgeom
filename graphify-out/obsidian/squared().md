---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 178"
location: "L264"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# squared()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:264](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:264)

```cpp
std::string squared(const std::string& s) { return (s.size() == 1 ? s : "(" + s + ")") + "^2"; }
```
<!-- context:end -->

## Connections
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[from_axis()]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178