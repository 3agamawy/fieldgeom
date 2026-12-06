---
source_file: "tests/compile_test.cpp"
type: "code"
community: "Expected Shell Data"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Expected_Shell_Data
---

# codes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[compile_test.cpp]] · [tests/compile_test.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/compile_test.cpp:47)

```cpp
std::vector<std::string> codes(const Compiled& c) {
  std::vector<std::string> out;
  for (const fg::Diagnostic& d : c.diagnostics) {
    out.push_back(d.code);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[Compiled]] - `references` [EXTRACTED]
- [[TEST()_6]] - `calls` [EXTRACTED]
- [[compile_test.cpp]] - `contains` [EXTRACTED]
- [[string_48]] - `references` [EXTRACTED]
- [[vector_58]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Expected_Shell_Data