---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L180"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# datum_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:180](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:180)

```cpp
std::string_view datum_name(DatumKind k) {
  switch (k) {
    case DatumKind::Point:
      return "point";
    case DatumKind::Axis:
      return "axis";
    case DatumKind::Plane:
      return "plane";
    case DatumKind::Frame:
      return "frame";
  }
  return "?";
}
```
<!-- context:end -->

## Connections
- [[dot-datum()]] - `calls` [INFERRED]
- [[DatumKind]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[string_view_32]] - `references` [EXTRACTED]
- [[to_json()_1]] - `calls` [INFERRED]
- [[validate()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers