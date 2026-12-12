---
source_file: "bench/design_speed.cpp"
type: "code"
community: "Community 69"
location: "L119"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_69
---

# fail()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[design_speed.cpp]] · [bench/design_speed.cpp:119](vscode://file/C:/Users/3agamawy/fieldgeom/bench/design_speed.cpp:119)

```cpp
bool fail(const std::string& what, const std::string& why) {
  std::printf("  %s: %s\n", what.c_str(), why.c_str());
  return false;
}
```
<!-- context:end -->

## Connections
- [[check()_4]] - `calls` [EXTRACTED]
- [[design_speed.cpp]] - `contains` [EXTRACTED]
- [[string_129]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_69