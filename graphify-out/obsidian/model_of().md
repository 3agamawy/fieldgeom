---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Diagnostics Counts"
location: "L55"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Counts
---

# model_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_test.cpp]] · [tests/fingerprint_test.cpp:55](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:55)

```cpp
Model model_of(const std::string& file) {
  const fg::io::ImportResult r = import_step(file);
  EXPECT_EQ(r.parts.size(), 1U) << file;
  return r.parts.empty() ? Model{} : r.parts[0].model;
}
```
<!-- context:end -->

## Connections
- [[Model_27]] - `references` [EXTRACTED]
- [[TEST()_25]] - `calls` [EXTRACTED]
- [[code_of()_1]] - `calls` [EXTRACTED]
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[import_step()]] - `calls` [INFERRED]
- [[string_89]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Counts