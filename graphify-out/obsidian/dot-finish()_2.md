---
source_file: "src/boundary/table.cpp"
type: "code"
community: "Community 20"
location: "L824"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_20
---

# .finish()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[table.cpp]] · [src/boundary/table.cpp:824](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:824)

```cpp
  // ------------------------------------------------------------------------- 5. the solid
  void finish(Table& out) {
    auto model = std::make_shared<brep::Model>();
    std::map<std::uint32_t, std::uint32_t> surfaces;
    std::map<std::uint32_t, std::uint32_t> curves;
    std::map<std::uint32_t, std::uint32_t> vertices;
    const auto vertex = [&](std::uint32_t c) {
      const auto [at, fresh] =
          vertices.emplace(c, static_cast<std::uint32_t>(model->vertices.size()));
      if (fresh) model->vertices.push_back({corners_[c].p, {}});
      return at->second;
    };
    for (const Edge& e : edges_) {
      const Curve& k = curves_[e.curve];
      const auto [at, fresh] =
          curves.emplace(e.curve, static_cast<std::uint32_t>(model->curves.size()));
      if (fresh) {
        brep::Curve c;
        c.kind = k.kind;
        c.frame = k.f;
        c.params = {k.a, k.b};
        if (k.kind == CurveKind::Circle) c.params[1] = 0.0;
        if (k.kind == CurveKind::BSpline) {
          c.params = {};
          c.spline = static_cast<std::uint32_t>(model->splines.size());
          brep::BSplineCurve b;
          b.degree = 3;
          b.points = k.bezier;
          const auto pieces = k.bezier.size() / 3;
          for (std::size_t i = 0; i <= pieces; ++i) {
            b.knots.insert(b.knots.end(), i == 0 || i == pieces ? 4 : 3, static_cast<double>(i));
          }
          model->splines.push_back(std::move(b));
        }
        model->curves.push_back(std::move(c));
      }
      model->edges.push_back({at->second, vertex(e.c0), vertex(e.c1), e.t0, e.t1, true, {}});
    }
    brep::Shell shell;
    auto from = std::make_shared<std::vector<compile::FaceFrom>>();
    for (const Face& f : faces_) {
      const Carrier& c = carriers_[f.carrier];
      const auto [at, fresh] =
          surfaces.emplace(f.carrier, static_cast<std::uint32_t>(model->surfaces.size()));
      if (fresh) {
        brep::Surface s;
        s.kind = c.kind;
        s.frame = c.f;
        if (c.kind == SurfaceKind::Torus) {
          s.params = {c.big, c.r};
        } else if (c.kind == SurfaceKind::Cone) {
          s.params = {c.r, std::atan(c.k)};
        } else if (c.kind != SurfaceKind::Plane) {
          s.params = {c.r};
        }
        model->surfaces.push_back(s);
      }
      brep::Face face;
      face.surface = at->second;
      face.same_sense = f.out;
      for (const Loop& l : f.loops) {
        brep::Loop loop;
        for (const Half& h : l.halves) loop.coedges.push_back({h.edge, !use_of(h).forward});
        face.loops.push_back(std::move(loop));
      }
      shell.faces.push_back(static_cast<std::uint32_t>(model->faces.size()));
      model->faces.push_back(std::move(face));
      from->push_back(origin(f));
    }
    brep::Solid solid;
    solid.shells.push_back(std::move(shell));
    model->solids.push_back(std::move(solid));

    Diagnostics said;
    const brep::ModelCheck check = brep::check(*model, -1.0, said);
    const double gaps = check.solids.at(0).measured_tolerance;
    // What a file is allowed, a table of ours is not: no edge with four faces, no loop turned.
    const brep::ShellCheck& made = check.solids.at(0).shells.at(0);
    if (!made.closed || made.shared_edges != 0 || made.turned_loops != 0)
      throw Refused{"the faces do not close"};
```
*… 25 more lines: [src/boundary/table.cpp:823-927](vscode://file/C:/Users/3agamawy/fieldgeom/src/boundary/table.cpp:823)*
<!-- context:end -->

## Connections
- [[dot-hold_against_the_formula()]] - `calls` [EXTRACTED]
- [[dot-origin()]] - `calls` [EXTRACTED]
- [[dot-run()_3]] - `calls` [EXTRACTED]
- [[dot-use_of()]] - `calls` [EXTRACTED]
- [[Builder_1]] - `method` [EXTRACTED]
- [[FaceSet_1]] - `references` [INFERRED]
- [[Table]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_20