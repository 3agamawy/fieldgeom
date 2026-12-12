---
source_file: "apps/service/service.cpp"
type: "code"
community: "Community 122"
location: "L1052"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_122
---

# .direct()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::service::Service::Impl::direct` · in [[service.cpp]] · [apps/service/service.cpp:1052](vscode://file/C:/Users/3agamawy/fieldgeom/apps/service/service.cpp:1052)

```cpp
  // Plan A: one picture straight from the field (api::SurfacePath::Direct).
  std::string direct(const std::shared_ptr<Model>& m, const Request& q) {
    const JsonValue in = body_of(q);
    const JsonValue* camera = in.get("camera");
    if (camera == nullptr || camera->type != JsonValue::Type::Object) {
      throw Refused(400, "camera is not an object");
    }
    api::DirectRequest asked;
    asked.camera.eye = vec(camera->get("eye"), "eye");
    asked.camera.target = vec(camera->get("target"), "target");
    if (camera->get("up") != nullptr) asked.camera.up = vec(camera->get("up"), "up");
    const JsonValue* perspective = camera->get("perspective");
    asked.camera.perspective = perspective != nullptr && perspective->flag;
    asked.camera.height = number(camera->get("height"), "height");
    const double width = number(camera->get("width"), "width");
    const double rows = number(camera->get("rows"), "rows");
    if (width < 1.0 || rows < 1.0 || width * rows > kMostPixels || width != std::floor(width) ||
        rows != std::floor(rows)) {
      throw Refused(400, "a picture has 1 to 1048576 pixels");
    }
    asked.camera.width = static_cast<std::uint32_t>(width);
    asked.camera.rows = static_cast<std::uint32_t>(rows);
    if (!view::valid(asked.camera)) throw Refused(400, "the camera describes no picture");
    if (in.get("tolerance") != nullptr) {
      asked.options.tolerance = number(in.get("tolerance"), "tolerance");
    }
    asked.options.within_mm = kLookWithin;
    if (const JsonValue* cut = in.get("cut"); cut != nullptr) {
      if (cut->type != JsonValue::Type::Object) throw Refused(400, "cut is not an object");
      const Vec3 normal = vec(cut->get("normal"), "normal");
      const double length = norm(normal);
      if (!(length > 0.0) || !std::isfinite(length)) throw Refused(400, "the cut has no direction");
      asked.options.cut =
          view::CutPlane{normal / length, number(cut->get("offset"), "offset") / length};
    }
    std::shared_ptr<Work> work = begin(m, "direct");
    {
      // A turn of the camera does not make the coarse cells again.
      const std::lock_guard<std::mutex> lock(m->mutex);
      if (m->occupancy_of == work->scene) asked.occupancy = m->occupancy;
    }
    work->direct = engine->view_direct(work->scene, std::move(asked));
    return add(std::move(work));
  }
```
<!-- context:end -->

## Connections
- [[dot-Refused()]] - `calls` [EXTRACTED]
- [[dot-add()_22]] - `calls` [EXTRACTED]
- [[dot-begin()_1]] - `calls` [EXTRACTED]
- [[dot-routes()]] - `calls` [EXTRACTED]
- [[JsonValue]] - `references` [INFERRED]
- [[Model_2]] - `references` [EXTRACTED]
- [[Request]] - `references` [EXTRACTED]
- [[body_of()]] - `calls` [EXTRACTED]
- [[impl_]] - `method` [EXTRACTED]
- [[norm()_3]] - `calls` [INFERRED]
- [[number()_2]] - `calls` [EXTRACTED]
- [[shared_ptr_2]] - `references` [EXTRACTED]
- [[string_10]] - `references` [EXTRACTED]
- [[vec()]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_122