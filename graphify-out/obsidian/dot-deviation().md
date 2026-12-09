---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 32"
location: "L574"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_32
---

# .deviation()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::deviation` · in [[service.cpp]] · [apps/service/service.cpp:574](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:574)

```cpp
  std::string deviation(const std::shared_ptr<Model>& m, const Request& q) {
    io::TriangleMesh mesh;
    std::string why;
    if (!io::read_stl(q.body, mesh, why)) throw Refused(400, "the STL was not read: " + why);
    // Points all over the mesh, not only at its corners: a large flat triangle can hide a hole.
    Vec3 lo = mesh.points.front();
    Vec3 hi = lo;
    for (const Vec3& p : mesh.points) {
      lo = {std::min(lo.x, p.x), std::min(lo.y, p.y), std::min(lo.z, p.z)};
      hi = {std::max(hi.x, p.x), std::max(hi.y, p.y), std::max(hi.z, p.z)};
    }
    io::refine(mesh, norm(hi - lo) / 100.0, kMostMapTriangles);
    std::shared_ptr<Work> work = look(m, "deviation", mesh.points);
    work->mesh = std::move(mesh);
    work->name = std::string(io::base_name(q.get_param_value("name")));
    return add(std::move(work));
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-add()_15]] - `calls` [EXTRACTED]
- [[dot-look()_2]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request_1]] - `references` [EXTRACTED]
- [[impl__1]] - `method` [EXTRACTED]
- [[shared_ptr_25]] - `references` [EXTRACTED]
- [[string_64]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_32