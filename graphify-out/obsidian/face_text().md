---
source_file: "src/feature/check.cpp"
type: "code"
community: "Fixture Solid Builders"
location: "L170"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Fixture_Solid_Builders
---

# face_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[featurecheck.cpp]] · [src/feature/check.cpp:170](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/check.cpp:170)

```cpp
std::string face_text(const FaceName& n) {
  return "\"" + n.role + "\"" + (n.number == 1 ? "" : " " + std::to_string(n.number));
}
```
<!-- context:end -->

## Connections
- [[dot-face()_1]] - `calls` [EXTRACTED]
- [[dot-of()_1]] - `calls` [EXTRACTED]
- [[FaceName]] - `references` [EXTRACTED]
- [[featurecheck.cpp]] - `contains` [EXTRACTED]
- [[string_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Fixture_Solid_Builders