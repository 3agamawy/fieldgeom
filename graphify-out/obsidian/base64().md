---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 149"
location: "L18"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# base64()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:18](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:18)

```cpp
// Bytes as base64 text.
std::string base64(const std::vector<unsigned char>& bytes) {
  static const char kDigits[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/";
  std::string out;
  out.reserve((bytes.size() + 2) / 3 * 4);
  for (std::size_t i = 0; i < bytes.size(); i += 3) {
    const std::size_t n = std::min<std::size_t>(3, bytes.size() - i);
    std::uint32_t v = 0;
    for (std::size_t k = 0; k < 3; ++k) v = (v << 8) | (k < n ? bytes[i + k] : 0U);
    out += kDigits[(v >> 18) & 63];
    out += kDigits[(v >> 12) & 63];
    out += n > 1 ? kDigits[(v >> 6) & 63] : '=';
    out += n > 2 ? kDigits[v & 63] : '=';
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[string_14]] - `references` [EXTRACTED]
- [[vector_21]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149