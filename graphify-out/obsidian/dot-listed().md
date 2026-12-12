---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L798"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .listed()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:798](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:798)

```cpp
  // A model or a job as the state lists it.
  JsonValue listed(const char* list, const std::string& id) {
    const JsonValue state = parse(get("/state"));
    for (const JsonValue& x : state.get(list)->items) {
      if (std::to_string(x.get("id")->count) == id) return x;
    }
    ADD_FAILURE() << list << " " << id << " is not listed";
    return {};
  }
```
<!-- context:end -->

## Connections
- [[dot-change()]] - `calls` [EXTRACTED]
- [[dot-get()_6]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[parse()]] - `calls` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43