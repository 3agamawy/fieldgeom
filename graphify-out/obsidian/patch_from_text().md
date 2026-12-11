---
source_file: "include/fieldgeom/core/patch_id.h"
type: "code"
community: "Community 100"
location: "L140"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_100
---

# patch_from_text()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch_id.h]] · [include/fieldgeom/core/patch_id.h:140](vscode://file/C:/Users/3agamawy/fieldgeom/include/fieldgeom/core/patch_id.h:140)

```cpp
// Refused: anything but 16 hexadecimal digits, and a role that is not one.
inline std::optional<PatchId> patch_from_text(std::string_view text) {
  if (text.size() != 16) return std::nullopt;
  std::uint64_t bits = 0;
  for (const char c : text) {
    std::uint64_t digit = 0;
    if (c >= '0' && c <= '9') {
      digit = static_cast<std::uint64_t>(c - '0');
    } else if (c >= 'a' && c <= 'f') {
      digit = static_cast<std::uint64_t>(c - 'a') + 10;
    } else {
      return std::nullopt;
    }
    bits = (bits << 4) | digit;
  }
  if (!is_role(static_cast<std::uint8_t>(bits >> 56))) return std::nullopt;
  return PatchId::from_bits(bits);
}
```
<!-- context:end -->

## Connections
- [[dot-from_bits()]] - `calls` [EXTRACTED]
- [[PatchId]] - `references` [EXTRACTED]
- [[is_role()]] - `calls` [EXTRACTED]
- [[optional]] - `references` [EXTRACTED]
- [[patch_from_json()]] - `calls` [INFERRED]
- [[patch_id.h]] - `contains` [EXTRACTED]
- [[string_view_1]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_100