---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L110"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .id_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:110](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:110)

```cpp
  static std::string id_of(const std::string& answer) {
    const JsonValue v = parse(answer);
    const JsonValue* id = v.get("id");
    return id == nullptr ? "0" : std::to_string(id->count);
  }
```
<!-- context:end -->

## Connections
- [[dot-load()_2]] - `calls` [EXTRACTED]
- [[ServiceTest]] - `method` [EXTRACTED]
- [[TEST()_11]] - `calls` [INFERRED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[parse()_1]] - `calls` [EXTRACTED]
- [[string_84]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43