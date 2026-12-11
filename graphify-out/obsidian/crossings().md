---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L348"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# crossings()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:348](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:348)

```cpp
std::size_t crossings(const JsonValue& view) {
  std::size_t n = 0;
  for (const JsonValue& d : view.get("field")->get("diagnostics")->items) {
    n += d.get("code")->text == "face_set.crossing" ? 1 : 0;
  }
  return n;
}
```
<!-- context:end -->

## Connections
- [[dot-get()_6]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[size_t_41]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43