---
source_file: "src/brep/check.cpp"
type: "code"
community: "Community 117"
location: "L17"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_117
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[brepcheck.cpp]] · [src/brep/check.cpp:17](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/check.cpp:17)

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
- [[check()]] - `calls` [EXTRACTED]
- [[string_2]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_117