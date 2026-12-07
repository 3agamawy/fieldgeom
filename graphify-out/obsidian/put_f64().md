---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 148"
location: "L42"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_148
---

# put_f64()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:42](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:42)

```cpp
void put_f64(std::vector<unsigned char>& out, double v) {
  std::uint64_t bits = 0;
  std::memcpy(&bits, &v, sizeof bits);
  put(out, bits);
}
```
<!-- context:end -->

## Connections
- [[put()]] - `calls` [EXTRACTED]
- [[vector_21]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_148