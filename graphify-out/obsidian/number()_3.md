---
source_file: "src/brep/check.cpp"
type: "code"
community: "Web Stack Licences"
location: "L15"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Web_Stack_Licences
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:15](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:15)

```cpp
std::string number(double v) {
  char buf[32];
  const auto r = std::to_chars(buf, buf + sizeof buf, v);
  return std::string(buf, r.ptr);
}
```
<!-- context:end -->

## Connections
- [[brepcheck.cpp]] - `contains` [EXTRACTED]
- [[check()_2]] - `calls` [EXTRACTED]
- [[string_57]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Web_Stack_Licences