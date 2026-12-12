---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L976"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .pick()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::pick` · in [[service.cpp]] · [apps/service/service.cpp:976](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:976)

```cpp
  static std::string pick(Model& m, const Request& q) {
    const std::shared_ptr<const api::Scene> scene = m.solid();
    const JsonValue in = body_of(q);
    const Vec3 origin = vec(in.get("origin"), "origin");
    const Vec3 way = vec(in.get("direction"), "direction");
    const double length = norm(way);
    if (!(length > 0.0) || !std::isfinite(length)) throw Refused(400, "direction has no length");
    const Vec3 dir = way / length;
    const std::shared_ptr<const compile::Program> field = scene->field();
    const Vec3 centre = 0.5 * (field->bounds.lo + field->bounds.hi);
    double from = 0.0;
    double to = norm(origin - centre) + norm(field->bounds.hi - field->bounds.lo);
    if (!std::isfinite(to)) to = 1e6;
    // The half that is cut away is not there for the ray.
    if (const JsonValue* keep = in.get("keep"); keep != nullptr) {
      const Vec3 normal = vec(keep->get("normal"), "the normal of the cut");
      const double along = dot(normal, dir);
      const double above = dot(normal, origin - vec(keep->get("point"), "the point of the cut"));
      if (along > 0.0) {
        from = std::max(from, -above / along);
      } else if (along < 0.0) {
        to = std::min(to, -above / along);
      } else if (above < 0.0) {
        to = -1.0;
      }
    }
    query::RayHit hit;
    if (from <= to) hit = query::ray_cast(*field, origin + from * dir, dir, to - from);
    const bool cut = hit.started_inside && from > 0.0;
    JsonWriter w;
    w.begin_object();
    w.key("hit").flag(hit.hit);
    w.key("certain").flag(hit.certain);
    w.key("cut").flag(cut);  // the click is on the cut face, inside the material
    if (hit.hit) {
      std::optional<query::Closest> closest;
      if (cut) closest = query::closest_point(*field, hit.point);
      w.key("within").number(hit.within);
      {
        const std::lock_guard<std::mutex> lock(m.mutex);
        w.key("patch").count(m.table.index(hit.sample.patch));
      }
      w.key("sample");
      cli::sample_json(*scene, hit.point, hit.sample, closest, w);
    }
    w.end_object();
    return w.take();
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-field()_2]] - `calls` [INFERRED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[JsonWriter]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[dot()_5]] - `calls` [INFERRED]
- [[impl_]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[string_10]] - `references` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122