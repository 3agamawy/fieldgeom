---
source_file: "tests/shape_fingerprint_test.cpp"
type: "code"
community: "Community 254"
location: "L82"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_254
---

# parts()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_fingerprint_test.cpp]] · [tests/shape_fingerprint_test.cpp:82](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_fingerprint_test.cpp:82)

```cpp
std::vector<std::pair<std::string, Part>> parts() {
  std::vector<std::pair<std::string, Part>> out;
  for (const char* f : kFiles) out.emplace_back(f, part_of(f));
  out.emplace_back("everything", everything());
  return out;
}
```
<!-- context:end -->

## Connections
- [[Part_4]] - `references` [EXTRACTED]
- [[TEST()_15]] - `calls` [EXTRACTED]
- [[everything()]] - `calls` [EXTRACTED]
- [[pair_5]] - `references` [EXTRACTED]
- [[part_of()_1]] - `calls` [EXTRACTED]
- [[shape_fingerprint_test.cpp]] - `contains` [EXTRACTED]
- [[string_60]] - `references` [EXTRACTED]
- [[vector_65]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_254