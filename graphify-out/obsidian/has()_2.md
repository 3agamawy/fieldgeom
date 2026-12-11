---
source_file: "tests/patch_id_test.cpp"
type: "code"
community: "Community 230"
location: "L229"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_230
---

# has()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id_test.cpp]] · [tests/patch_id_test.cpp:229](vscode://file/C:/Users/3agamawy/fieldgeom/tests/patch_id_test.cpp:229)

```cpp
bool has(const std::vector<fg::Diagnostic>& found, const std::string& code) {
  for (const fg::Diagnostic& d : found) {
    if (d.code == code) return true;
  }
  return false;
}
```
<!-- context:end -->

## Connections
- [[Diagnostic]] - `references` [EXTRACTED]
- [[TEST()_18]] - `calls` [EXTRACTED]
- [[patch_id_test.cpp]] - `contains` [EXTRACTED]
- [[string_57]] - `references` [EXTRACTED]
- [[vector_58]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_230