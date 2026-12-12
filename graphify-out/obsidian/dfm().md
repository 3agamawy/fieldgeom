---
source_file: "src/api/checks.cpp"
type: "code"
community: "Community 390"
location: "L187"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_390
---

# dfm()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[apichecks.cpp]] · [src/api/checks.cpp:187](vscode://file/C:/Users/3agamawy/fieldgeom/src/api/checks.cpp:187)

```cpp
DfmReport dfm(const Scene& scene, const DfmRequest& request, unsigned threads, JobContext& job) {
  DfmReport r;
  r.check = request.check;
  if (scene.program == nullptr) {
    r.note = "the model has no field";
    return r;
  }
  const std::unique_ptr<eval::Evaluator> evaluator =
      eval::make_reference_evaluator(scene.program, std::max(1U, threads));
  const dfm::Body body{scene.program.get(), evaluator.get()};
  std::unique_ptr<eval::Evaluator> other_evaluator;
  dfm::Body other;
  if (request.other != nullptr && request.other->program != nullptr) {
    other_evaluator = eval::make_reference_evaluator(request.other->program, std::max(1U, threads));
    other = {request.other->program.get(), other_evaluator.get()};
  }
  if (request.check == DfmCheck::Clearance) {
    if (other.program == nullptr) {
      r.note = "a clearance is between two bodies: the second one is missing or has no field";
      return r;
    }
    r.clearance = dfm::clearance(body, other, request.clearance, job);
    return r;
  }
  if (request.check == DfmCheck::Walls && !(request.under > 0.0)) {
    r.note = "a thickness above 0 is needed: what is thinner is listed";
    return r;
  }
  if (request.check == DfmCheck::Corners && !(request.tool_radius > 0.0)) {
    r.note = "a tool radius above 0 is needed";
    return r;
  }
  // The points the part is looked at: one for every cell its surface passes through.
  view::WitnessOptions how;
  how.spacing = request.spacing;
  how.pieces = false;  // the points are places to measure at, not drawn
  if (!(how.spacing > 0.0)) {
    // Coarser than a picture needs: a check is asked again and again while a part is designed.
    const Box3& box = scene.program->bounds;
    if (box.is_finite()) {
      how.spacing =
          std::max({box.hi.x - box.lo.x, box.hi.y - box.lo.y, box.hi.z - box.lo.z}) / 96.0;
    }
  }
  const view::WitnessCache cache = view::witnesses(*scene.program, *evaluator, how, job);
  r.spacing = cache.cells.size;
  if (cache.points.empty()) {
    r.note = cache.note.empty() ? "the part has no surface to look at" : cache.note;
    return r;
  }
  switch (request.check) {
    case DfmCheck::Walls:
      r.walls = dfm::thin_walls(body, cache.points, request.under, job);
      break;
    case DfmCheck::Corners: {
      mesh::ExportOptions cells;
      cells.cell = r.spacing;
      const mesh::ExportMesh mesh = mesh::export_mesh(*scene.program, *evaluator, cells, job);
      if (mesh.triangles.empty()) {
        r.note = mesh.note.empty() ? "the part has no surface to look at" : mesh.note;
        return r;
      }
      const mesh::Creases creases = mesh::creases(*scene.program, *evaluator, mesh);
      r.corners = dfm::corners(body, creases, cache.points, request.tool_radius, unit(request.way));
      break;
    }
    case DfmCheck::Reach:
      r.reach = dfm::reach(body, other, cache.points, unit(request.way), request.reach, job);
      break;
    case DfmCheck::Clearance:
      break;
  }
  return r;
}
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[DfmReport]] - `references` [EXTRACTED]
- [[DfmRequest_2]] - `references` [EXTRACTED]
- [[JobContext]] - `references` [EXTRACTED]
- [[Scene_30]] - `references` [EXTRACTED]
- [[apichecks.cpp]] - `contains` [EXTRACTED]
- [[unit()_6]] - `calls` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_390