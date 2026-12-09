---
source_file: "tests/determinism_test.cpp"
type: "code"
community: "Community 248"
location: "L66"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_248
---

# update_wanted()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[determinism_test.cpp]] · [tests/determinism_test.cpp:66](vscode://file/C:/Users/3agamawy/fieldgeom/tests/determinism_test.cpp:66)

```cpp
bool update_wanted() {
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4996)  // getenv: read before any thread exists
#endif
  const char* const value = std::getenv("FG_UPDATE_DIGESTS");
#ifdef _MSC_VER
#pragma warning(pop)
#endif
  return value != nullptr && std::string(value) == "1";
}
```
<!-- context:end -->

## Connections
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[determinism_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_248