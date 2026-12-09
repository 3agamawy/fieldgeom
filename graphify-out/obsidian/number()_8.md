---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 97"
location: "L144"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_97
---

# number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:144](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:144)

```cpp
// Over HTTP an endless bound is null.
double number(const JsonValue& v) {
  return v.type == JsonValue::Type::Null ? std::numeric_limits<double>::infinity() : v.number;
}
```
<!-- context:end -->

## Connections
- [[JsonValue]] - `references` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_97