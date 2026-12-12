---
source_file: "tests/seam_free_test.cpp"
type: "code"
community: "Community 279"
location: "L415"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_279
---

# model_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[seam_free_test.cpp]] · [tests/seam_free_test.cpp:415](vscode://file/C:/Users/3agamawy/fieldgeom/tests/seam_free_test.cpp:415)

```cpp
brep::Model model_of(const std::string& file) {
  const fg::io::ImportResult r = import_step(file);
  EXPECT_EQ(r.parts.size(), 1U) << file;
  return r.parts.empty() ? brep::Model{} : r.parts[0].model;
}
```
<!-- context:end -->

## Connections
- [[Model_25]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[seam_free_test.cpp]] - `contains` [EXTRACTED]
- [[string_78]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_279