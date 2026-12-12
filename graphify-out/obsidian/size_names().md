---
source_file: "apps/service/face.cpp"
type: "code"
community: "Community 403"
location: "L262"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_403
---

# size_names()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face.cpp]] · [apps/service/face.cpp:262](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/face.cpp:262)

```cpp
// What each number of a basic shape is, in the order a shape file lists them. A plane has no
// sizes: its surface says all there is.
std::span<const std::string_view> size_names(graph::Kind kind) {
  static constexpr std::string_view kSphere[] = {"diameter"};
  static constexpr std::string_view kBox[] = {"length along x", "length along y", "length along z"};
  static constexpr std::string_view kCylinder[] = {"diameter", "height"};
  static constexpr std::string_view kCapsule[] = {"diameter", "length between its two centres"};
  static constexpr std::string_view kCone[] = {"diameter at the bottom", "diameter at the top",
                                               "height"};
  static constexpr std::string_view kTorus[] = {"ring diameter", "tube diameter"};
  switch (kind) {
    case graph::Kind::Sphere:
      return kSphere;
    case graph::Kind::Box:
      return kBox;
    case graph::Kind::Cylinder:
      return kCylinder;
    case graph::Kind::Capsule:
      return kCapsule;
    case graph::Kind::Cone:
      return kCone;
    case graph::Kind::Torus:
      return kTorus;
    default:
      return {};
  }
}
```
<!-- context:end -->

## Connections
- [[Kind_34]] - `references` [EXTRACTED]
- [[face.cpp]] - `contains` [EXTRACTED]
- [[sizes_json()]] - `calls` [EXTRACTED]
- [[span_43]] - `references` [EXTRACTED]
- [[string_view_29]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_403