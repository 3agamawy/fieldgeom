---
source_file: "tests/face_set_test.cpp"
type: "code"
community: "Community 175"
location: "L92"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_175
---

# at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_test.cpp]] · [tests/face_set_test.cpp:92](vscode://file/C:/Users/3agamawy/fieldgeom/tests/face_set_test.cpp:92)

```cpp
std::string at(const Loaded& l, Vec3 p) {
  char text[160];
  std::snprintf(text, sizeof text, " %s at (%.17g, %.17g, %.17g)", l.file.c_str(), p.x, p.y, p.z);
  return text;
}
```
<!-- context:end -->

## Connections
- [[Loaded]] - `references` [EXTRACTED]
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[face_set_test.cpp]] - `contains` [EXTRACTED]
- [[string_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_175