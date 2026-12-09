---
source_file: "apps/fg/view_slices.cpp"
type: "code"
community: "Community 199"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_199
---

# put()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[view_slices.cpp]] · [apps/fg/view_slices.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/apps/fg/view_slices.cpp:36)

```cpp
// The bytes of a number, lowest first, whatever the machine.
template <typename Bits>
void put(std::vector<unsigned char>& out, Bits bits) {
  for (std::size_t k = 0; k < sizeof(Bits); ++k) {
    out.push_back(static_cast<unsigned char>((bits >> (8 * k)) & 0xff));
  }
}
```
<!-- context:end -->

## Connections
- [[put_f32()]] - `calls` [EXTRACTED]
- [[put_f32_up()]] - `calls` [EXTRACTED]
- [[put_f64()]] - `calls` [EXTRACTED]
- [[vector_44]] - `references` [EXTRACTED]
- [[view_slices.cpp]] - `contains` [EXTRACTED]
- [[view_slices_json()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_199