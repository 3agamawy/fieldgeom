---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L551"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .slice()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::slice` · in [[service.cpp]] · [apps/service/service.cpp:551](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:551)

```cpp
  std::string slice(const std::shared_ptr<Model>& m, const Request& q) {
    const JsonValue in = body_of(q);
    query::SliceRequest s;
    const Vec3 u = vec(in.get("u"), "u");
    const Vec3 v = vec(in.get("v"), "v");
    if (std::abs(norm(u) - 1.0) > 1e-6 || std::abs(norm(v) - 1.0) > 1e-6 ||
        std::abs(dot(u, v)) > 1e-6) {
      throw Refused(400, "u and v are not two unit vectors at right angles");
    }
    s.plane = Frame3{vec(in.get("origin"), "origin"), u, v, cross(u, v)};
    s.width = number(in.get("width"), "width");
    s.height = number(in.get("height"), "height");
    const double nx = number(in.get("nx"), "nx");
    const double ny = number(in.get("ny"), "ny");
    if (!(s.width > 0.0) || !(s.height > 0.0) || nx < 2 || ny < 2 ||
        nx * ny > static_cast<double>(kMostSlicePoints)) {
      throw Refused(400, "a cut needs a size, at least 2 points a side and at most a million");
    }
    s.nx = static_cast<std::uint32_t>(nx);
    s.ny = static_cast<std::uint32_t>(ny);
    return add(look(m, "slice", query::slice_points(s)));
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-add()_15]] - `calls` [EXTRACTED]
- [[dot-look()_2]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request_1]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[number()_6]] - `calls` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32