---
source_file: "src/view/direct.cpp"
type: "code"
community: "Community 345"
location: "L138"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_345
---

# to_string()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[direct.cpp]] · [src/view/direct.cpp:138](vscode://file/C:/Users/3agamawy/fieldgeom/src/view/direct.cpp:138)

```cpp
const char* to_string(Hit h) noexcept {
  switch (h) {
    case Hit::None:
      return "none";
    case Hit::Certified:
      return "certified";
    case Hit::NotProven:
      return "not proven";
    case Hit::Open:
      return "open";
    case Hit::Cut:
      return "cut";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[Hit_4]] - `references` [EXTRACTED]
- [[direct.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_345