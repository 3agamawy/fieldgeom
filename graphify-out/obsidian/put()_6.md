---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L11"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:11](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:11)

```cpp
void put(JsonWriter& w, const Vec3& v) {
  w.begin_array(true).number(v.x).number(v.y).number(v.z).end_array();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[write_json()_2]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390