---
source_file: "tests/compile_test.cpp"
type: "code"
community: "Community 222"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_222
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
- [[TEST()_45]] - `calls` [EXTRACTED]
- [[compile_test.cpp]] - `contains` [EXTRACTED]
- [[string_58]] - `references` [EXTRACTED]
- [[vector_67]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_222