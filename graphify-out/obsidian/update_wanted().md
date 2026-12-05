---
source_file: "tests/report_test.cpp"
type: "code"
community: "Python Tools and Fixtures"
location: "L48"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# update_wanted()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:48](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:48)

```cpp
bool update_wanted() {
#ifdef _MSC_VER
#pragma warning(push)
#pragma warning(disable : 4996)  // getenv: read before any thread exists
#endif
  const char* const value = std::getenv("FG_UPDATE_REPORTS");
#ifdef _MSC_VER
#pragma warning(pop)
#endif
  return value != nullptr && std::string(value) == "1";
}
```
<!-- context:end -->

## Connections
- [[TEST_P()_1]] - `calls` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures