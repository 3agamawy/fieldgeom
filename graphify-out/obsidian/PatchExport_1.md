---
source_file: "bench/freeform_trial.cpp"
type: "code"
community: "Community 210"
location: "L36"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_210
---

# PatchExport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport` · [bench/freeform_trial.cpp:36](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:36)

```cpp
// Cuts the freeform faces of a solid into the pieces of the trial.
class PatchExport {
 public:
  static trial::Part part(const std::vector<const PatchFace*>& faces, const Vec3& centre) {
    trial::Part out;
    out.centre[0] = centre.x;
    out.centre[1] = centre.y;
    out.centre[2] = centre.z;
    std::vector<Box> boxes;
    for (const PatchFace* f : faces) {
      add(*f, centre, out, boxes);
    }
    std::vector<std::uint32_t> order(out.pieces.size());
    std::iota(order.begin(), order.end(), 0U);
    if (!order.empty()) {
      grow(out, boxes, order);
    }
    return out;
  }
  // A place of a face, and the surface's normal there.
  template <class Random>
  static bool place(const PatchFace& f, Random& unit, Vec3& at, Vec3& normal) {
    const auto n = static_cast<double>(f.leaves_.size());
    const PatchFace::Leaf& l = f.leaves_[static_cast<std::size_t>(unit() * n)];
    const double u = l.u0 + unit() * (l.u1 - l.u0);
    const double v = l.v0 + unit() * (l.v1 - l.v0);
    if (f.inside(u, v) != Tri::Yes) {
      return false;
    }
    const SurfacePoint q = point_at(f.surface_, u, v);
    const Vec3 c = cross(q.u, q.v);
    at = q.at;
    normal = norm(c) > 0.0 ? c / norm(c) : Vec3{};
    return true;
  }

 private:
  struct Box {
    float lo[3], hi[3];
  };
  // A polynomial of degree 3 in s and in t, both from -0.5 to 0.5.
  struct Cubic {
    Vec3 c[4][4];
  };
  // A product of two derivatives: its value in the middle, the most it can differ from that, and
  // how much of that goes with s and with t.
  struct Range {
    double middle = 0.0;
    double off = 0.0;
    double with[2] = {0.0, 0.0};
  };
  static constexpr int kDeepest = 14;
  static constexpr std::size_t kMost = 400000;  // pieces: beyond that they are not cut any more
  static constexpr double kFit = 1e-5;
  static constexpr double kUneven = 0.1;

  static float down(double x) {
    return std::nextafter(static_cast<float>(x), -std::numeric_limits<float>::infinity());
  }
  static float up(double x) {
    return std::nextafter(static_cast<float>(x), std::numeric_limits<float>::infinity());
  }

  // Derivative number a in s and b in t.
  static Cubic derived(const Cubic& f, int a, int b) {
    Cubic out;
    for (int i = a; i < 4; ++i) {
      for (int j = b; j < 4; ++j) {
        double by = 1.0;
        for (int k = 0; k < a; ++k) by *= i - k;
        for (int k = 0; k < b; ++k) by *= j - k;
        out.c[i - a][j - b] = by * f.c[i][j];
      }
    }
    return out;
  }
  // How far a place is from the one in the middle at most.
  static double spread(const Cubic& f) {
    double sum = 0.0;
    for (int i = 0; i < 4; ++i) {
```
*… 249 more lines: [bench/freeform_trial.cpp:35-363](vscode://file/C:/Users/3agamawy/fieldgeom/bench/freeform_trial.cpp:35)*
<!-- context:end -->

## Connections
- [[dot-across()_1]] - `method` [EXTRACTED]
- [[dot-add()_16]] - `method` [EXTRACTED]
- [[dot-around()_1]] - `method` [EXTRACTED]
- [[dot-cut()_1]] - `method` [EXTRACTED]
- [[dot-derived()_1]] - `method` [EXTRACTED]
- [[dot-down()_2]] - `method` [EXTRACTED]
- [[dot-fit()]] - `method` [EXTRACTED]
- [[dot-grow()_3]] - `method` [EXTRACTED]
- [[dot-part()]] - `method` [EXTRACTED]
- [[dot-place()_2]] - `method` [EXTRACTED]
- [[dot-product()_2]] - `method` [EXTRACTED]
- [[dot-spread()_1]] - `method` [EXTRACTED]
- [[dot-up()_2]] - `method` [EXTRACTED]
- [[Box_2]] - `contains` [EXTRACTED]
- [[Cubic]] - `contains` [EXTRACTED]
- [[Range_3]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp]] - `contains` [EXTRACTED]
- [[freeform_trial.cpp_1]] - `contains` [EXTRACTED]
- [[kDeepest_2]] - `defines` [EXTRACTED]
- [[kFit]] - `defines` [EXTRACTED]
- [[kMost_2]] - `defines` [EXTRACTED]
- [[kUneven]] - `defines` [EXTRACTED]
- [[size_t_69]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_210