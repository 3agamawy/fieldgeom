---
source_file: "src/brep/patch_pieces.cpp"
type: "code"
community: "Community 26"
location: "L33"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_26
---

# PatchExport

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchExport` · in [[patch_pieces.cpp]] · [src/brep/patch_pieces.cpp:33](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:33)

```cpp
// Friend of PatchFace.
class PatchExport {
 public:
  PatchExport(const PatchFace& f, double sense, const Vec3& mid, double solid, Pieces& out)
      : solid_(solid),
        f_(f),
        s_(f.surface_),
        sense_(sense),
        mid_(mid),
        out_(out),
        first_(out.all.size()),
        root_(static_cast<std::uint32_t>(out.nodes.size())),
        size_(static_cast<std::size_t>(f.surface_.size())) {
    // The polynomial that is 1 at kAt[k] and 0 at the other three, by powers of s and by its
    // control points.
    for (int k = 0; k < 4; ++k) {
      double poly[4] = {1.0, 0.0, 0.0, 0.0};
      int degree = 0;
      for (int m = 0; m < 4; ++m) {
        if (m == k) {
          continue;
        }
        const double by = 1.0 / (kAt[k] - kAt[m]);
        ++degree;
        for (int i = degree; i >= 0; --i) {
          poly[i] = by * ((i > 0 ? poly[i - 1] : 0.0) - kAt[m] * poly[i]);
        }
      }
      std::copy(poly, poly + 4, power_[k]);
      // The control points of a polynomial are its polar form at 3, 2, 1 and 0 times -0.5, the rest
      // 0.5.
      for (int i = 0; i < 4; ++i) {
        const double x[3] = {i > 2 ? 0.5 : -0.5, i > 1 ? 0.5 : -0.5, i > 0 ? 0.5 : -0.5};
        control_[k][i] = poly[0] + poly[1] * (x[0] + x[1] + x[2]) / 3.0 +
                         poly[2] * (x[0] * x[1] + x[0] * x[2] + x[1] * x[2]) / 3.0 +
                         poly[3] * x[0] * x[1] * x[2];
      }
      values(s_.du, kAt[k] + 0.5, at_u_[k]);
      values(s_.dv, kAt[k] + 0.5, at_v_[k]);
    }
    raise(s_.du, raise_u_);
    raise(s_.dv, raise_v_);
  }

  void run() {
    const Vec3 size = f_.box_.hi - f_.box_.lo;
    size_of_face_ = norm(size);
    // Few points have their nearest place on a face that is small against the solid, so more of
    // those may be left to the reference.
    uneven_ =
        std::clamp(kUneven * 0.05 * solid_ / std::max(size_of_face_, 1e-300), kUneven, kMostUneven);
    for (const PatchFace::Leaf& l : f_.leaves_) {
      find_poles(l);
    }
    // And a face gets about as many pieces as its share of the solid. One that wants more for its
    // second derivatives is cut again, less finely: a point near a piece whose second derivatives
    // change more is found by searching, or else left to the reference.
    const double share = size_of_face_ / std::max(solid_, size_of_face_);
    budget_ = std::max(kFewest,
                       static_cast<std::size_t>(static_cast<double>(kMostPieces) * share * share));
    for (;;) {
      over_ = false;
      for (const PatchFace::Leaf& l : f_.leaves_) {
        leaf_ = {l.u0, l.u1, l.v0, l.v1};
        const auto from = f_.points_.begin() + static_cast<std::ptrdiff_t>(l.first);
        cut(std::vector<Control>(from, from + static_cast<std::ptrdiff_t>(size_)), leaf_, 0, l.cut);
        if (over_) {
          break;
        }
      }
      if (!over_) {
        break;
      }
      uneven_ = uneven_ > kLooseUneven ? kInf : 4.0 * uneven_;
      if (uneven_ == kInf) {  // the last time: past kMostPieces nothing is cut any more
        budget_ = std::numeric_limits<std::size_t>::max();
      }
      out_.all.resize(first_);
      out_.rest.clear();
      boxes_.clear();
```
*… 321 more lines: [src/brep/patch_pieces.cpp:32-432](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_pieces.cpp:32)*
<!-- context:end -->

## Connections
- [[dot-PatchExport()]] - `method` [EXTRACTED]
- [[dot-across()_2]] - `method` [EXTRACTED]
- [[dot-around()_2]] - `method` [EXTRACTED]
- [[dot-cut()_2]] - `method` [EXTRACTED]
- [[dot-derived()]] - `method` [EXTRACTED]
- [[dot-down()_1]] - `method` [EXTRACTED]
- [[dot-find_poles()]] - `method` [EXTRACTED]
- [[dot-fit()_1]] - `method` [EXTRACTED]
- [[dot-flat()]] - `method` [EXTRACTED]
- [[dot-grow()_4]] - `method` [EXTRACTED]
- [[dot-product()_3]] - `method` [EXTRACTED]
- [[dot-raise()]] - `method` [EXTRACTED]
- [[dot-run()_16]] - `method` [EXTRACTED]
- [[dot-spread()_2]] - `method` [EXTRACTED]
- [[dot-trim()]] - `method` [EXTRACTED]
- [[dot-uneven_at()]] - `method` [EXTRACTED]
- [[dot-up()_1]] - `method` [EXTRACTED]
- [[dot-values()]] - `method` [EXTRACTED]
- [[Box3]] - `references` [EXTRACTED]
- [[Cubic_1]] - `contains` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[Pieces_9]] - `references` [EXTRACTED]
- [[Range_4]] - `contains` [EXTRACTED]
- [[Stretch2]] - `contains` [EXTRACTED]
- [[Vec3]] - `references` [EXTRACTED]
- [[at_side_]] - `defines` [EXTRACTED]
- [[at_u_]] - `defines` [EXTRACTED]
- [[at_v_]] - `defines` [EXTRACTED]
- [[boxes__2]] - `defines` [EXTRACTED]
- [[budget__4]] - `defines` [EXTRACTED]
- [[control_]] - `defines` [EXTRACTED]
- [[errors_]] - `defines` [EXTRACTED]
- [[first__1]] - `defines` [EXTRACTED]
- [[kAt]] - `defines` [EXTRACTED]
- [[kDeepest_3]] - `defines` [EXTRACTED]
- [[kFewest]] - `defines` [EXTRACTED]
- [[kFit_1]] - `defines` [EXTRACTED]
- [[kInPart]] - `defines` [EXTRACTED]
- [[kInf]] - `defines` [EXTRACTED]
- [[kLooseUneven]] - `defines` [EXTRACTED]
- [[kMostParts_2]] - `defines` [EXTRACTED]
- [[kMostPieces]] - `defines` [EXTRACTED]
- [[kMostUneven]] - `defines` [EXTRACTED]
- [[kStill]] - `defines` [EXTRACTED]
- [[kUneven_1]] - `defines` [EXTRACTED]
- [[leaf_]] - `defines` [EXTRACTED]
- [[mid__1]] - `defines` [EXTRACTED]
- [[over_]] - `defines` [EXTRACTED]
- [[patch_pieces.cpp]] - `contains` [EXTRACTED]
- [[poles_]] - `defines` [EXTRACTED]
- [[power_]] - `defines` [EXTRACTED]
- [[raise_u_]] - `defines` [EXTRACTED]
- [[raise_v_]] - `defines` [EXTRACTED]
- [[root__1]] - `defines` [EXTRACTED]
- [[sense__1]] - `defines` [EXTRACTED]
- [[size__3]] - `defines` [EXTRACTED]
- [[size_of_face_]] - `defines` [EXTRACTED]
- [[size_t_37]] - `references` [EXTRACTED]
- [[solid_]] - `defines` [EXTRACTED]
- [[steepest_]] - `defines` [EXTRACTED]
- [[uint32_t_55]] - `references` [EXTRACTED]
- [[uneven_]] - `defines` [EXTRACTED]
- [[vector_87]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_26