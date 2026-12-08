---
source_file: "src/graph/fingerprint.cpp"
type: "code"
community: "Community 178"
location: "L281"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# most()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[graphfingerprint.cpp]] · [src/graph/fingerprint.cpp:281](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/fingerprint.cpp:281)

```cpp
// The largest of them. `exact`: the distance to the corner where more than one is above 0.
std::string most(const std::vector<std::string>& of, bool exact) {
  std::string list;
  std::string corner;
  for (const std::string& s : of) {
    list += (list.empty() ? "" : ", ") + s;
    corner += (corner.empty() ? "" : " + ") + ("max(" + s + ", 0)^2");
  }
  if (!exact) return "max(" + list + ")";
  return "sqrt(" + corner + ") + min(max(" + list + "), 0)";
}
```
<!-- context:end -->

## Connections
- [[dot-decide()]] - `calls` [INFERRED]
- [[dot-leaf()_1]] - `calls` [EXTRACTED]
- [[graphfingerprint.cpp]] - `contains` [EXTRACTED]
- [[string_24]] - `references` [EXTRACTED]
- [[vector_50]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178