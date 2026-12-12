---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1191"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .deviation()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::deviation` · in [[service.cpp]] · [apps/service/service.cpp:1191](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1191)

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
    std::shared_ptr<Work> work = begin(m, "deviation");
    api::ScanRequest asked;
    asked.mesh = std::move(mesh);
    asked.options.within_mm = kLookWithin;
    // The part is looked at as closely as the scan was refined: no closer.
    asked.report.spacing = norm(hi - lo) / 100.0;
    {
      const std::lock_guard<std::mutex> lock(m->mutex);
      if (m->witnesses_of == work->scene) asked.points = m->witnesses;
    }
    work->scan = engine->scan(work->scene, std::move(asked));
    work->name = std::string(io::base_name(q.get_param_value("name")));
    return add(std::move(work));
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-begin()_1]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122