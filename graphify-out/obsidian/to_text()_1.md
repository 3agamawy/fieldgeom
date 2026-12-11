---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 57"
location: "L133"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_57
---

# to_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:133](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:133)

```cpp
// The record as text: 16 lower-case hexadecimal digits, the highest first. JSON carries it this
// way, because a JSON number cannot hold 64 bits in every reader.
inline std::string to_text(PatchId p) {
  static constexpr char kDigits[] = "0123456789abcdef";
  std::string out(16, '0');
  for (int i = 0; i < 16; ++i) out[i] = kDigits[(p.bits >> (60 - 4 * i)) & 0xF];
  return out;
}
```
<!-- context:end -->

## Connections
- [[PatchId]] - `references` [EXTRACTED]
- [[patch_id.h]] - `contains` [EXTRACTED]
- [[patch_json()_1]] - `calls` [INFERRED]
- [[string_101]] - `references` [EXTRACTED]
- [[write_text()]] - `calls` [INFERRED]

#graphify/code #graphify/EXTRACTED #community/Community_57