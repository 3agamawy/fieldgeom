---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 144"
location: "L53"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_144
---

# put_f32_up()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:53](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:53)

```cpp
// As a float32 that is not below the number: a bound stays a bound.
void put_f32_up(std::vector<unsigned char>& out, double v) {
  float f = static_cast<float>(v);
  if (static_cast<double>(f) < v) f = std::nextafter(f, std::numeric_limits<float>::infinity());
  std::uint32_t bits = 0;
  std::memcpy(&bits, &f, sizeof bits);
  put(out, bits);
}
```
<!-- context:end -->

## Connections
- [[put()_1]] - `calls` [EXTRACTED]
- [[vector_24]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_144