---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Reader Test Helpers"
location: "L407"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Test_Helpers
---

# count_at()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:407](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:407)

```cpp
std::uint64_t count_at(const fg::io::ImportResult& r, const std::string& code, std::uint64_t id) {
  std::uint64_t n = 0;
  for (const fg::Diagnostic& d : r.diagnostics.items()) {
    if (d.code == code && d.entity_id == id) ++n;
  }
  return n;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[string_23]] - `references` [EXTRACTED]
- [[uint64_t_11]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Test_Helpers