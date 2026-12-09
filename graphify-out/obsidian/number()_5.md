---
source_file: "src/compile/compile.cpp"
type: "code"
community: "Community 27"
location: "L30"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_27
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile.cpp]] · [src/compile/compile.cpp:30](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/compile.cpp:30)

```cpp
std::string number(double x) {
  char buffer[40];
  std::snprintf(buffer, sizeof buffer, "%.17g", x);
  return buffer;
}
```
<!-- context:end -->

## Connections
- [[dot-sizes()]] - `calls` [EXTRACTED]
- [[dot-transform_of()]] - `calls` [EXTRACTED]
- [[compile.cpp]] - `contains` [EXTRACTED]
- [[string_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_27