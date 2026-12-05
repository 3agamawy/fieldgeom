---
source_file: "tests/spline_test.cpp"
type: "code"
community: "Reader Test Helpers"
location: "L403"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Reader_Test_Helpers
---

# import_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[spline_test.cpp]] · [tests/spline_test.cpp:403](vscode://file/C:/Users/3agamawy/fieldgeom/tests/spline_test.cpp:403)

```cpp
fg::io::ImportResult import_text(const std::string& text) {
  return fg::step::read(text, "variant.stp", fg::null_job_context());
}
```
<!-- context:end -->

## Connections
- [[dot-Ring()]] - `calls` [EXTRACTED]
- [[ImportResult]] - `references` [EXTRACTED]
- [[TEST()_5]] - `calls` [EXTRACTED]
- [[spline_test.cpp]] - `contains` [EXTRACTED]
- [[string_18]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Reader_Test_Helpers