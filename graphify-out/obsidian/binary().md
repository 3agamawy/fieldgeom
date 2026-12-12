---
source_file: "tests/stl_test.cpp"
type: "code"
community: "Community 421"
location: "L25"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_421
---

# binary()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[stl_test.cpp]] · [tests/stl_test.cpp:25](vscode://file/C:/Users/3agamawy/fieldgeom/tests/stl_test.cpp:25)

```cpp
std::string binary(const TriangleMesh& m, const char* title = "solid by a program") {
  std::string out(80, '\0');
  std::memcpy(out.data(), title, std::strlen(title));
  const auto count = static_cast<std::uint32_t>(m.triangles.size() / 3);
  out.append(reinterpret_cast<const char*>(&count), 4);
  for (std::uint32_t t = 0; t < count; ++t) {
    float v[12] = {};
    for (std::size_t k = 0; k < 3; ++k) {
      const Vec3& p = m.points[m.triangles[3 * t + k]];
      v[3 + 3 * k] = static_cast<float>(p.x);
      v[4 + 3 * k] = static_cast<float>(p.y);
      v[5 + 3 * k] = static_cast<float>(p.z);
    }
    out.append(reinterpret_cast<const char*>(v), 48);
    out.append(2, '\0');
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[TEST()_37]] - `calls` [EXTRACTED]
- [[TriangleMesh]] - `references` [EXTRACTED]
- [[stl_test.cpp]] - `contains` [EXTRACTED]
- [[string_111]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_421