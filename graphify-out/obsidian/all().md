---
source_file: "tests/shape_v1_test.cpp"
type: "code"
community: "Community 129"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_129
---

# all()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[shape_v1_test.cpp]] · [tests/shape_v1_test.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/tests/shape_v1_test.cpp:53)

```cpp
std::string all(const fg::Diagnostics& found) {
  std::string out;
  for (const fg::Diagnostic& d : found.items()) out += d.code + ": " + d.message + "\n";
  return out;
}
```
<!-- context:end -->

## Connections
- [[dot-items()]] - `calls` [INFERRED]
- [[Diagnostics]] - `references` [EXTRACTED]
- [[shape_v1_test.cpp]] - `contains` [EXTRACTED]
- [[string_52]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_129