---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L817"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# .same()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:817](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:817)

```cpp
  static bool same(const JsonValue& got, const fg::eval::Sample& s) {
    return bits(number(*got.get("value"))) == bits(s.value) &&
           bits(number(*got.get("error_bound"))) == bits(s.error_bound) &&
           got.get("status")->text == fg::eval::to_string(s.status);
  }
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[Sample_37]] - `references` [EXTRACTED]
- [[ServiceDocumentTest]] - `method` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[bits()_1]] - `calls` [EXTRACTED]
- [[number()_9]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43