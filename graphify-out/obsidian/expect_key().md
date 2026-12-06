---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Community 53"
location: "L86"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_53
---

# expect_key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:86](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:86)

```cpp
const char* expect_key(graph::Expect e) {
  switch (e) {
    case graph::Expect::Some:
      return "some";
    case graph::Expect::Ring:
      return "ring";
    case graph::Expect::None:
      return "none";
  }
  return "";
}
```
<!-- context:end -->

## Connections
- [[Expect]] - `references` [EXTRACTED]
- [[features.cpp]] - `contains` [EXTRACTED]
- [[write_json()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_53