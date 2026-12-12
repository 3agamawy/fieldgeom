---
source_file: "tests/shape_v1_test.cpp"
type: "code"
community: "Community 217"
location: "L58"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_217
---

# set_to_rewrite()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_v1_test.cpp]] · [tests/shape_v1_test.cpp:58](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_v1_test.cpp:58)

```cpp
bool set_to_rewrite() {
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4996)  // getenv: read here only, never written
#endif
  const char* v = std::getenv("FG_REWRITE_SHAPES");
#ifdef _MSC_VER
#pragma warning(pop)
#endif
  return v != nullptr && std::string(v) == "1";
}
```
<!-- context:end -->

## Connections
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[shape_v1_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_217