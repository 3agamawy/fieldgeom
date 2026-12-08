---
source_file: "src/boundary/curves.cpp"
type: "code"
community: "Community 111"
location: "L478"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_111
---

# place()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[curves.cpp]] · [src/boundary/curves.cpp:478](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/curves.cpp:478)

```cpp
// ----------------------------------------------------------------------------- the basics
std::string place(const Vec3& p) {
  char text[96];
  std::snprintf(text, sizeof text, "(%.4f, %.4f, %.4f)", p.x, p.y, p.z);
  return text;
}
```
<!-- context:end -->

## Connections
- [[dot-hold_against_the_formula()]] - `calls` [INFERRED]
- [[dot-join()_1]] - `calls` [INFERRED]
- [[dot-stretch()]] - `calls` [INFERRED]
- [[Vec3]] - `references` [EXTRACTED]
- [[curves.cpp]] - `contains` [EXTRACTED]
- [[follow()]] - `calls` [EXTRACTED]
- [[followed()]] - `calls` [EXTRACTED]
- [[meet()]] - `calls` [EXTRACTED]
- [[pipe_and_bend()]] - `calls` [EXTRACTED]
- [[plane_cylinder()]] - `calls` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_111