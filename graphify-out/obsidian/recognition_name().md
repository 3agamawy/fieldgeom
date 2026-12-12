---
source_file: "src/feature/recognise.cpp"
type: "code"
community: "Community 306"
location: "L596"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_306
---

# recognition_name()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[recognise.cpp]] · [src/feature/recognise.cpp:596](vscode://file/C:/Users/3agamawy/fieldgeom/src/feature/recognise.cpp:596)

```cpp
std::string_view recognition_name(Recognition r) {
  switch (r) {
    case Recognition::Recognized:
      return "recognized";
    case Recognition::Ambiguous:
      return "ambiguous";
    case Recognition::Unsupported:
      return "unsupported";
  }
  return "unsupported";
}
```
<!-- context:end -->

## Connections
- [[Recognition]] - `references` [EXTRACTED]
- [[plan_edit()]] - `calls` [INFERRED]
- [[recognise.cpp]] - `contains` [EXTRACTED]
- [[string_view_27]] - `references` [EXTRACTED]
- [[write_members()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_306