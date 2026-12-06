---
source_file: "tests/prim_support.h"
type: "code"
community: "Diagnostics Test Helpers"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Diagnostics_Test_Helpers
---

# label()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[prim_support.h]] · [tests/prim_support.h:47](vscode://file/C:/Users/3agamawy/fieldgeom/tests/prim_support.h:47)

```cpp
inline std::string label(const Case& c) {
  std::string s(fg::prim::name(c.shape));
  for (int i = 0; i < fg::prim::param_count(c.shape); ++i) {
    s += ' ' + std::to_string(c.k[static_cast<std::size_t>(i)]);
  }
  return s;
}
```
<!-- context:end -->

## Connections
- [[Case]] - `references` [EXTRACTED]
- [[TEST()_9]] - `calls` [INFERRED]
- [[prim_support.h]] - `contains` [EXTRACTED]
- [[string_34]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Diagnostics_Test_Helpers