---
source_file: "src/mesh/export.cpp"
type: "code"
community: "Community 211"
location: "L594"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_211
---

# stl_bytes()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[export.cpp]] · [src/mesh/export.cpp:594](vscode://file/C:/Users/3agamawy/fieldgeom/src/mesh/export.cpp:594)

```cpp
std::string stl_bytes(const ExportMesh& mesh) {
  const std::uint32_t count = static_cast<std::uint32_t>(mesh.triangles.size() / 3);
  std::string out(80, '\0');
  const char title[] = "fieldgeom export mesh, millimetres";
  std::memcpy(out.data(), title, sizeof title - 1);
  const auto put = [&](const void* bytes, std::size_t n) {
    out.append(static_cast<const char*>(bytes), n);
  };
  put(&count, 4);
  for (std::uint32_t t = 0; t < count; ++t) {
    const Vec3& a = mesh.points[mesh.triangles[3 * t]];
    const Vec3& b = mesh.points[mesh.triangles[3 * t + 1]];
    const Vec3& c = mesh.points[mesh.triangles[3 * t + 2]];
    Vec3 n = cross(b - a, c - a);
    const double l = norm(n);
    n = l > 0.0 ? n / l : Vec3{};
    const float numbers[12] = {
        static_cast<float>(n.x), static_cast<float>(n.y), static_cast<float>(n.z),
        static_cast<float>(a.x), static_cast<float>(a.y), static_cast<float>(a.z),
        static_cast<float>(b.x), static_cast<float>(b.y), static_cast<float>(b.z),
        static_cast<float>(c.x), static_cast<float>(c.y), static_cast<float>(c.z)};
    put(numbers, sizeof numbers);
    const std::uint16_t nothing = 0;
    put(&nothing, 2);
  }
  return out;
}
```
<!-- context:end -->

## Connections
- [[ExportMesh]] - `references` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[export.cpp]] - `contains` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[string_94]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_211