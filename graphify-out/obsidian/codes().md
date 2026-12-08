---
source_file: "tests/part21_test.cpp"
type: "code"
community: "Community 145"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_145
---

# codes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[part21_test.cpp]] · [tests/part21_test.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/tests/part21_test.cpp:53)

```cpp
std::vector<std::string> codes(const fg::Diagnostics& d) {
  std::vector<std::string> out;
  for (const auto& item : d.items()) out.push_back(item.code);
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[TEST()_21]] - `calls` [EXTRACTED]
- [[part21_test.cpp]] - `contains` [EXTRACTED]
- [[string_14]] - `references` [EXTRACTED]
- [[vector_17]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_145