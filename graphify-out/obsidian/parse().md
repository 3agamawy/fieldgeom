---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L52"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# parse()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:52](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:52)

```cpp
JsonValue parse(const std::string& text) {
  JsonValue v;
  fg::JsonError e;
  EXPECT_TRUE(fg::parse_json(text, v, e)) << e.message << "\n" << text.substr(0, 300);
  return v;
}
```
<!-- context:end -->

## Connections
- [[dot-ended()]] - `calls` [EXTRACTED]
- [[dot-id_of()]] - `calls` [EXTRACTED]
- [[dot-listed()]] - `calls` [EXTRACTED]
- [[dot-probe()_3]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [EXTRACTED]
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]
- [[unpack()_1]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43