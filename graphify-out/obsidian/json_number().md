---
source_file: "tests/cli_test.cpp"
type: "code"
community: "Community 212"
location: "L124"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_212
---

# json_number()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[cli_test.cpp]] · [tests/cli_test.cpp:124](vscode://file/C:/Users/3agamawy/fieldgeom/tests/cli_test.cpp:124)

```cpp
// A number as the tool's JSON writes it.
std::string json_number(double v) {
  fg::JsonWriter w;
  w.number(v);
  std::string text = w.take();
  while (!text.empty() && (text.back() == '\n' || text.back() == '\r')) text.pop_back();
  return text;
}
```
<!-- context:end -->

## Connections
- [[JsonWriter]] - `references` [INFERRED]
- [[TEST()_4]] - `calls` [EXTRACTED]
- [[cli_test.cpp]] - `contains` [EXTRACTED]
- [[string_33]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_212