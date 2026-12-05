---
source_file: "tests/report_test.cpp"
type: "code"
community: "Python Tools and Fixtures"
location: "L39"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Python_Tools_and_Fixtures
---

# model_names()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[report_test.cpp]] · [tests/report_test.cpp:39](vscode://file/C:/Users/3agamawy/fieldgeom/tests/report_test.cpp:39)

```cpp
std::vector<std::string> model_names() {
  std::vector<std::string> names;
  for (const fs::directory_entry& e : fs::directory_iterator(kModels)) {
    if (e.path().extension() == ".stp") names.push_back(e.path().filename().string());
  }
  std::sort(names.begin(), names.end());
  return names;
}
```
<!-- context:end -->

## Connections
- [[TEST()_12]] - `calls` [EXTRACTED]
- [[report_test.cpp]] - `contains` [EXTRACTED]
- [[string_30]] - `references` [EXTRACTED]
- [[vector_31]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Python_Tools_and_Fixtures