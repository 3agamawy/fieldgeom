---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 149"
location: "L47"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_149
---

# put_f32()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:47](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:47)

```cpp
void put_f32(std::vector<unsigned char>& out, double v) {
  const float f = static_cast<float>(v);
  std::uint32_t bits = 0;
  std::memcpy(&bits, &f, sizeof bits);
  put(out, bits);
}
```
<!-- context:end -->

## Connections
- [[put()]] - `calls` [EXTRACTED]
- [[vector_20]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_149