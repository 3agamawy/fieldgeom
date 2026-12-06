---
source_file: "src/graph/feature.cpp"
type: "code"
community: "Fixture Part Writers"
location: "L194"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Part_Writers
---

# datum_arg_count()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[feature.cpp]] · [src/graph/feature.cpp:194](vscode://file/C:/Users/3agamawy/fieldgeom/src/graph/feature.cpp:194)

```cpp
int datum_arg_count(DatumKind k) {
  switch (k) {
    case DatumKind::Point:
      return 3;
    case DatumKind::Axis:
    case DatumKind::Plane:
      return 6;
    case DatumKind::Frame:
      return 12;
  }
  return 0;
}
```
<!-- context:end -->

## Connections
- [[DatumKind]] - `references` [EXTRACTED]
- [[feature.cpp]] - `contains` [EXTRACTED]
- [[validate()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Part_Writers