---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L157"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:157](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:157)

```cpp
// Over HTTP an endless bound is null.
double number(const JsonValue& v) {
  return v.type == JsonValue::Type::Null ? std::numeric_limits<double>::infinity() : v.number;
}
```
<!-- context:end -->

## Connections
- [[dot-same()_1]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43