---
source_file: "src/io/stl.cpp"
type: "code"
community: "Community 104"
location: "L40"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_104
---

# read_binary()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl.cpp]] · [src/io/stl.cpp:40](vscode://file/C:/Users/3agamawy/fieldgeom/src/io/stl.cpp:40)

```cpp
bool read_binary(std::string_view bytes, std::size_t count, TriangleMesh& out, std::string& why) {
  Corners corners(out);
  for (std::size_t i = 0; i < count; ++i) {
    float v[9];
    for (std::size_t k = 0; k < 9; ++k) {
      std::uint32_t bits = 0;
      for (std::size_t b = 0; b < 4; ++b) {
        const auto byte = static_cast<unsigned char>(bytes[84 + 50 * i + 12 + 4 * k + b]);
        bits |= static_cast<std::uint32_t>(byte) << (8 * b);
      }
      std::memcpy(&v[k], &bits, 4);
    }
    const Vec3 p[3] = {{v[0], v[1], v[2]}, {v[3], v[4], v[5]}, {v[6], v[7], v[8]}};
    if (!finite(p[0]) || !finite(p[1]) || !finite(p[2])) {
      why = "triangle " + std::to_string(i + 1) + " has a corner that is not a number";
      return false;
    }
    triangle(out, corners, p);
  }
  return true;
}
```
<!-- context:end -->

## Connections
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[finite()]] - `calls` [EXTRACTED]
- [[read_stl()]] - `calls` [EXTRACTED]
- [[size_t_3]] - `references` [EXTRACTED]
- [[stl.cpp]] - `contains` [EXTRACTED]
- [[string_3]] - `references` [EXTRACTED]
- [[string_view_3]] - `references` [EXTRACTED]
- [[triangle()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_104