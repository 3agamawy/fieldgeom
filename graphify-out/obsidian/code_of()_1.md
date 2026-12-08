---
source_file: "tests/fingerprint_test.cpp"
type: "code"
community: "Community 196"
location: "L60"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_196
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
- [[TEST()_11]] - `calls` [EXTRACTED]
- [[fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[model_of()]] - `calls` [EXTRACTED]
- [[string_40]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_196