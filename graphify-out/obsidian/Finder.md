---
source_file: "src/compile/formula_edges.cpp"
type: "code"
community: "Community 28"
location: "L38"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_28
---

# Finder

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[formula_edges.cpp]] · [src/compile/formula_edges.cpp:38](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:38)

```cpp
class Finder {
 public:
  Finder(const Program& program, Formula& formula)
      : formula_(formula), view_(formula.view()), box_(program.bounds) {
    view_.edges = nullptr;
    view_.edge_count = 0;
    all_ = f::all_steps(view_);
  }

  bool run() {
    if (!std::isfinite(norm(box_.hi - box_.lo))) return false;
    size_ = norm(box_.hi - box_.lo);
    middle_ = 0.5 * (box_.lo + box_.hi);
    for (std::uint32_t i = 0; i < formula_.steps.size(); ++i) {
      const f::Step& s = formula_.steps[i];
      if (s.op == f::kOffset) return false;
      if (s.op <= f::kMaxLeaf) add(i);
    }
    const std::size_t n = surfaces_.size();
    near_.assign(n * n, view_.count > f::kMostActive ? 1 : 0);
    if (view_.count <= f::kMostActive) {
      std::vector<std::uint32_t> all(n);
      for (std::uint32_t i = 0; i < n; ++i) all[i] = i;
      find_pairs(middle_, 0.5 * (box_.hi - box_.lo) + Vec3{1e-3, 1e-3, 1e-3}, all_, all);
    }
    for (std::size_t a = 0; a < n; ++a) {
      for (std::size_t b = a + 1; b < n; ++b) {
        if (near_[a * n + b] == 0) continue;
        if (!meet(surfaces_[a], surfaces_[b])) meet_somehow(surfaces_[a], surfaces_[b]);
        if (formula_.edges.size() > kMostEdges) return false;
      }
    }
    return true;
  }

 private:
  // ------------------------------------------------------------------------------- the faces
  void add(std::uint32_t i) {
    const f::Step& step = formula_.steps[i];
    const Formula::Shape& s = formula_.shapes[i];
    const Vec3 at{s.at[0], s.at[1], s.at[2]};
    const Vec3 axis[3] = {{s.turn[0][0], s.turn[0][1], s.turn[0][2]},
                          {s.turn[1][0], s.turn[1][1], s.turn[1][2]},
                          {s.turn[2][0], s.turn[2][1], s.turn[2][2]}};
    const auto put = [&](Surface::Kind kind, Vec3 c, Vec3 n, double r, double tube,
                         std::uint32_t face) {
      if (((step.open >> face) & 1U) == 0U || face >= 18U) {
        surfaces_.push_back({kind, c, n, r, tube, i, face});
      }
    };
    const double* k = s.k;
    switch (s.kind) {
      case 0: {
        const Vec3 n = k[0] * axis[0] + k[1] * axis[1] + k[2] * axis[2];
        put(Surface::kPlane, at + k[3] * n, n, 0.0, 0.0, 0);
        break;
      }
      case 1:
        put(Surface::kBall, at, axis[2], k[0], 0.0, 0);
        break;
      case 2:
        for (std::uint32_t face = 0; face < 6; ++face) {
          const Vec3 n = ((face & 1U) != 0U ? 1.0 : -1.0) * axis[face / 2U];
          put(Surface::kPlane, at + k[face / 2U] * n, n, 0.0, 0.0, face);
        }
        break;
      case 3:
        put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
        put(Surface::kPlane, at - k[1] * axis[2], -1.0 * axis[2], 0.0, 0.0, 1);
        put(Surface::kPlane, at + k[1] * axis[2], axis[2], 0.0, 0.0, 2);
        break;
      case 4:
        put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
        put(Surface::kBall, at - k[1] * axis[2], axis[2], k[0], 0.0, 1);
        put(Surface::kBall, at + k[1] * axis[2], axis[2], k[0], 0.0, 2);
        break;
      case 5: {
        const double slope = (k[1] - k[0]) / (2.0 * k[2]);
        if (std::fabs(slope) < kParallel) {
          put(Surface::kCylinder, at, axis[2], k[0], 0.0, 0);
```
*… 320 more lines: [src/compile/formula_edges.cpp:38-437](vscode://file/C:/Users/3agamawy/fieldgeom/src/compile/formula_edges.cpp:38)*
<!-- context:end -->

## Connections
- [[dot-Finder()]] - `method` [EXTRACTED]
- [[dot-across()]] - `method` [EXTRACTED]
- [[dot-active()]] - `method` [EXTRACTED]
- [[dot-add()_10]] - `method` [EXTRACTED]
- [[dot-around()]] - `method` [EXTRACTED]
- [[dot-blank()]] - `method` [EXTRACTED]
- [[dot-both()]] - `method` [EXTRACTED]
- [[dot-circle()]] - `method` [EXTRACTED]
- [[dot-clear_around()]] - `method` [EXTRACTED]
- [[dot-clear_of()]] - `method` [EXTRACTED]
- [[dot-corner()_1]] - `method` [EXTRACTED]
- [[dot-far_from()]] - `method` [EXTRACTED]
- [[dot-find_pairs()]] - `method` [EXTRACTED]
- [[dot-line()_1]] - `method` [EXTRACTED]
- [[dot-meet()]] - `method` [EXTRACTED]
- [[dot-meet_plane()]] - `method` [EXTRACTED]
- [[dot-meet_somehow()]] - `method` [EXTRACTED]
- [[dot-meet_turned()]] - `method` [EXTRACTED]
- [[dot-normal()]] - `method` [EXTRACTED]
- [[dot-off_face()]] - `method` [EXTRACTED]
- [[dot-plate()]] - `method` [EXTRACTED]
- [[dot-point()_1]] - `method` [EXTRACTED]
- [[dot-run()_7]] - `method` [EXTRACTED]
- [[dot-set()]] - `method` [EXTRACTED]
- [[dot-walk()_1]] - `method` [EXTRACTED]
- [[Active]] - `references` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Formula_15]] - `references` [EXTRACTED]
- [[Piece_4]] - `contains` [EXTRACTED]
- [[Surface_1]] - `references` [EXTRACTED]
- [[Trace]] - `method` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[View_12]] - `references` [EXTRACTED]
- [[all_]] - `defines` [EXTRACTED]
- [[box__1]] - `defines` [EXTRACTED]
- [[formula_edges.cpp]] - `contains` [EXTRACTED]
- [[middle_]] - `defines` [EXTRACTED]
- [[near__2]] - `defines` [EXTRACTED]
- [[size__4]] - `defines` [EXTRACTED]
- [[surfaces_]] - `defines` [EXTRACTED]
- [[vector_75]] - `references` [EXTRACTED]
- [[view__1]] - `defines` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_28