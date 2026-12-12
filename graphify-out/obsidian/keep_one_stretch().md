---
source_file: "src/brep/patch.cpp"
type: "code"
community: "Community 116"
location: "L338"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_116
---

# keep_one_stretch()

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

in [[patch.cpp]] · [src/brep/patch.cpp:338](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:338)

```cpp
// A curve that meets its axis sweeps a surface that runs together in a point there, and a face
// never goes through such a point. Cuts the curve at those places and keeps the stretch that the
// face is on.
const char* keep_one_stretch(const Model& m, const Face& face, const Vec3& o, const Vec3& z,
                             Profile& c) {
  const auto n = static_cast<std::size_t>(c.degree) + 1;
  const std::size_t pieces = c.points.size() / n;
  const auto flat = [&](const Vec3& p) {  // how far from the axis, and how high
    return std::pair{norm(cross(p - o, z)), dot(p - o, z)};
  };
  const auto at = [&](const Profile& q, std::size_t piece, double t) {
    return patch::place(patch::evaluate(&q.points[piece * n], q.degree, 0, t, 0.0).at);
  };
  double size = 0.0;
  for (const Control& q : c.points) {
    size = std::max(size, norm(patch::place(q) - o));
  }
  const double on_axis = 1e-7 * (1.0 + size);
  constexpr int kSteps = 64;
  struct Place {
    std::size_t piece;
    double t;
  };
  std::vector<Place> cuts;  // inside the curve only
  for (std::size_t i = 0; i < pieces; ++i) {
    const auto radius = [&](double t) { return flat(at(c, i, t)).first; };
    for (int k = 0; k <= kSteps; ++k) {
      double lo = std::max(0.0, (k - 1.0) / kSteps);
      double hi = std::min(1.0, (k + 1.0) / kSteps);
      const double here = radius(static_cast<double>(k) / kSteps);
      if (here > radius(lo) || here > radius(hi) || here > 0.2 * size + on_axis) {
        continue;
      }
      for (int round = 0; round < 60; ++round) {
        const double a = lo + (hi - lo) / 3.0;
        const double b = hi - (hi - lo) / 3.0;
        (radius(a) <= radius(b) ? hi : lo) = radius(a) <= radius(b) ? b : a;
      }
      double t = 0.5 * (lo + hi);
      t = t < 1e-7 ? 0.0 : (t > 1.0 - 1e-7 ? 1.0 : t);
      if (radius(t) > on_axis || (t == 0.0 && i == 0) || (t == 1.0 && i + 1 == pieces)) {
        continue;
      }
      const Place cut = t == 1.0 ? Place{i + 1, 0.0} : Place{i, t};
      if (cuts.empty() || cut.piece != cuts.back().piece || cut.t - cuts.back().t > 1e-6) {
        cuts.push_back(cut);
      }
    }
  }
  if (cuts.empty()) {
    return nullptr;
  }
  std::vector<Profile> stretches;
  Place from{0, 0.0};
  cuts.push_back({pieces, 0.0});
  for (const Place& to : cuts) {
    Profile one;
    one.degree = c.degree;
    const auto param = [&](const Place& q) {
      return q.piece == pieces ? c.cuts[pieces]
                               : c.cuts[q.piece] + q.t * (c.cuts[q.piece + 1] - c.cuts[q.piece]);
    };
    one.cuts.push_back(param(from));
    for (std::size_t i = from.piece; i < pieces && i <= to.piece; ++i) {
      const double t0 = i == from.piece ? from.t : 0.0;
      const double t1 = i == to.piece ? to.t : 1.0;
      if (!(t1 > t0)) {
        continue;
      }
      std::vector<Control> part(c.points.begin() + static_cast<std::ptrdiff_t>(i * n),
                                c.points.begin() + static_cast<std::ptrdiff_t>((i + 1) * n));
      if (t0 > 0.0 || t1 < 1.0) {
        patch::keep(part.data(), c.degree, 0, 0, t0, t1);
      }
      one.points.insert(one.points.end(), part.begin(), part.end());
      one.cuts.push_back(i == to.piece ? param(to) : c.cuts[i + 1]);
    }
    stretches.push_back(std::move(one));
    from = to;
  }
```
*… 54 more lines: [src/brep/patch.cpp:335-468](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch.cpp:335)*
<!-- context:end -->

## Connections
- [[Face_3]] - `references` [EXTRACTED]
- [[Model_3]] - `references` [EXTRACTED]
- [[Profile_2]] - `references` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[boundary_points()]] - `calls` [EXTRACTED]
- [[cross()_3]] - `calls` [INFERRED]
- [[dot()_5]] - `calls` [INFERRED]
- [[from_revolution()]] - `calls` [EXTRACTED]
- [[hypot2()]] - `calls` [INFERRED]
- [[norm()_3]] - `calls` [INFERRED]
- [[patch.cpp]] - `contains` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_116