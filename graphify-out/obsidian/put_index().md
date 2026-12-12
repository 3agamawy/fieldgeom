---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# put_index()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:15](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:15)

```cpp
void put_index(JsonWriter& w, std::size_t index) {
  if (index == scan::kNone) {
    w.null();
  } else {
    w.count(index);
  }
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[size_t_51]] - `references` [EXTRACTED]
- [[write_json()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390