---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L634"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# write_json()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:634](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:634)

```cpp
void write_json(const RoundFeature& f, JsonWriter& w) {
  w.begin_object();
  write_members(f, w);
  w.end_object();
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [EXTRACTED]
- [[RoundFeature]] - `references` [EXTRACTED]
- [[RoundFeatures]] - `references` [EXTRACTED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[write_json()_1]] - `calls` [EXTRACTED]
- [[write_members()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306