---
source_file: "apps/fg/features.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L90"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# expect_key()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[features.cpp]] · [apps/fg/features.cpp:90](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/features.cpp:90)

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
- [[write_json()_3]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers