---
source_file: "src/brep/face_set_build.cpp"
type: "code"
community: "Community 151"
location: "L834"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_151
---

# .freeform()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[face_set_build.cpp]] · [src/brep/face_set_build.cpp:834](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/face_set_build.cpp:834)

```cpp
  // Prepares a freeform face. Returns why it cannot be evaluated, or nothing. The box is set as
  // soon as the surface is known. `inner` is what inner_uses says, use by use.
  std::string freeform(const Face& face, const std::vector<char>& inner, PFace& f) {
    PatchSurface surface;
    if (const char* why = patches_of(m, face, surface)) {
      return std::string("its surface ") + why;
    }
    bool first = true;
    for (const Control& c : surface.points) {
      const Vec3 p{c.x / c.w, c.y / c.w, c.z / c.w};
      f.box = first ? Box3{p, p} : hull(f.box, Box3{p, p});
      first = false;
    }
    f.boxed = f.box.is_finite();
    std::vector<BoundaryRun> runs;
    std::size_t use = 0;
    for (const Loop& loop : face.loops) {
      for (const CoEdge& ce : loop.coedges) {
        if (inner[use++] != 0) {
          continue;
        }
        const Edge& e = m.edges[ce.edge];
        const double from = ce.reversed ? e.t1 : e.t0;
        const double to = ce.reversed ? e.t0 : e.t1;
        runs.push_back({[this, &e, from, to](double t, Vec3& out) {
                          return point_on(m, e, from + (to - from) * t, out) && is_finite(out);
                        },
                        steps_along(m, e)});
      }
    }
    const auto made = std::make_shared<PatchFace>();
    if (const char* why = made->build(std::move(surface), f.sense, runs, d.info.tolerance)) {
      return std::string("its boundary ") + why;
    }
    f.box = made->box();
    f.parts = made->boxes(64);
    f.free = made;
    return {};
  }
```
<!-- context:end -->

## Connections
- [[dot-is_finite()]] - `calls` [INFERRED]
- [[dot-run()_4]] - `calls` [EXTRACTED]
- [[Builder_2]] - `method` [EXTRACTED]
- [[Face_6]] - `references` [EXTRACTED]
- [[PFace]] - `references` [EXTRACTED]
- [[patches_of()_1]] - `calls` [INFERRED]
- [[point_on()]] - `calls` [INFERRED]
- [[steps_along()]] - `calls` [INFERRED]
- [[string_18]] - `references` [EXTRACTED]
- [[vector_27]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_151