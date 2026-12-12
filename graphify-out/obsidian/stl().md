---
source_file: "tests/service_test.cpp"
type: "code"
community: "Community 43"
location: "L275"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_43
---

# stl()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[service_test.cpp]] · [tests/service_test.cpp:275](vscode://file/C:/Users/3agamawy/fieldgeom/tests/service_test.cpp:275)

```cpp
// An STL of the box, its top raised by `step` mm where x is above 20.
std::string stl(double step) {
  std::ostringstream out;
  out.precision(17);
  out << "solid box\n";
  const auto quad = [&](Vec3 a, Vec3 b, Vec3 c, Vec3 d) {
    for (const std::vector<Vec3>& t : {std::vector<Vec3>{a, b, c}, std::vector<Vec3>{a, c, d}}) {
      out << "facet normal 0 0 0\nouter loop\n";
      for (const Vec3& p : t) out << "vertex " << p.x << " " << p.y << " " << p.z << "\n";
      out << "endloop\nendfacet\n";
    }
  };
  const double x = 40;
  const double y = 30.5;
  const double z = 12.7;
  const double h = z + step;
  quad({0, 0, 0}, {0, y, 0}, {x, y, 0}, {x, 0, 0});
  quad({0, 0, z}, {20, 0, z}, {20, y, z}, {0, y, z});
  quad({20, 0, z}, {20, 0, h}, {20, y, h}, {20, y, z});
  quad({20, 0, h}, {x, 0, h}, {x, y, h}, {20, y, h});
  quad({0, 0, 0}, {0, 0, z}, {0, y, z}, {0, y, 0});
  quad({x, 0, 0}, {x, y, 0}, {x, y, h}, {x, 0, h});
  out << "endsolid box\n";
  return out.str();
}
```
<!-- context:end -->

## Connections
- [[TEST_F()]] - `calls` [EXTRACTED]
- [[service_test.cpp]] - `contains` [EXTRACTED]
- [[string_113]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_43