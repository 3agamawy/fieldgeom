---
source_file: "src/api/engine.cpp"
type: "code"
community: "Community 54"
location: "L425"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_54
---

# surface_path()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[engine.cpp]] · [src/api/engine.cpp:425](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/engine.cpp:425)

```cpp
bool surface_path(std::string_view text, SurfacePath& out) {
  for (const SurfacePath p : {SurfacePath::Mesh, SurfacePath::Direct, SurfacePath::Witnesses}) {
    if (text == to_string(p)) {
      out = p;
      return true;
    }
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[SurfacePath_2]] - `references` [EXTRACTED]
- [[engine.cpp]] - `contains` [EXTRACTED]
- [[string_view_36]] - `references` [EXTRACTED]
- [[to_string()_10]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_54