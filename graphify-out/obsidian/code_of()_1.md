---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Community 178"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_178
---

# code_of()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[fingerprint_test.cpp]] · [tests/fingerprint_test.cpp:60](vscode://file/C:/Users/3agamawy/fieldgeom/tests/fingerprint_test.cpp:60)

```cpp
std::string code_of(const std::string& file) { return fingerprint(model_of(file), 0).code; }
```
<!-- context:end -->

## Connections
- [[TEST()_10]] - `calls` [EXTRACTED]
- [[TEST()_24]] - `calls` [INFERRED]
- [[fingerprint()_1]] - `calls` [INFERRED]
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[model_of()]] - `calls` [EXTRACTED]
- [[string_28]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_178