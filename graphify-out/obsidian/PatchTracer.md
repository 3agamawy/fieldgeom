---
source_file: "src/brep/patch_trim.cpp"
type: "code"
community: "Community 155"
location: "L73"
tags:
  - graphify/code
  - graphify/EXTRACTED
  - community/Community_155
---

# PatchTracer

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

`fg::brep::PatchTracer` · in [[patch_trim.cpp]] · [src/brep/patch_trim.cpp:73](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:73)

```cpp
class PatchTracer {
 public:
  PatchTracer(PatchFace& f, double sense, double tolerance) : f_(f), s_(f.surface_), sense_(sense) {
    const Vec3 size = f.box_.hi - f.box_.lo;
    near_ = 4.0 * tolerance + 1e-7 * (1.0 + norm(size)) + s_.error;
    lo_[0] = s_.ku.front();
    hi_[0] = s_.ku.back();
    lo_[1] = s_.kv.front();
    hi_[1] = s_.kv.back();
    for (const int k : {0, 1}) {
      closed_[k] = true;
      for (int i = 0; i <= 16 && closed_[k]; ++i) {
        closed_[k] = norm(at_side(k, lo_[k], i / 16.0) - at_side(k, hi_[k], i / 16.0)) <= near_;
      }
      for (const int side : {0, 1}) {
        const double at = side == 0 ? lo_[k] : hi_[k];
        double wide = 0.0;
        for (int i = 1; i <= 16; ++i) {
          wide = std::max(wide, norm(at_side(k, at, i / 16.0) - at_side(k, at, 0.0)));
        }
        point_[k][side] = wide <= 1e-6 * (1.0 + norm(size));
        if (!closed_[k] && !point_[k][side]) {
          f_.ends_ |= static_cast<std::uint8_t>(1 << (2 * k + side));
        }
      }
    }
  }

  const char* run(std::span<const BoundaryRun> runs) {
    for (const BoundaryRun& r : runs) {
      pieces_.clear();
      if (const char* why = follow(r)) {
        return why;
      }
      for (std::vector<Sample>& piece : pieces_) {
        if (piece.size() >= 2) {
          add(piece);
        }
      }
    }
    return join();
  }

 private:
  struct Sample {
    double t = 0.0;
    double at[2] = {0.0, 0.0};
    double e = 0.0, f = 0.0, g = 0.0;  // how long steps in u and v are on the surface here
    double off = 0.0;  // how far the boundary strays up to the next sample, in scaled parameters
  };

  Vec3 at_side(int k, double side, double part) const {
    const double other = lo_[1 - k] + part * (hi_[1 - k] - lo_[1 - k]);
    return k == 0 ? point_at(s_, side, other).at : point_at(s_, other, side).at;
  }
  double scaled(const double* a, const double* b) const {
    return std::hypot(f_.scale_[0] * (a[0] - b[0]), f_.scale_[1] * (a[1] - b[1]));
  }

  // Moves a sample to the place of the surface near it that is nearest to x, and returns how far
  // that is from x.
  double settle(const Vec3& x, Sample& q) const {
    SurfacePoint p = point_at(s_, q.at[0], q.at[1]);
    double far = dot(p.at - x, p.at - x);
    for (int round = 0; round < 40; ++round) {
      const Vec3 d = p.at - x;
      const double gu = dot(d, p.u);
      const double gv = dot(d, p.v);
      const double e = dot(p.u, p.u);
      const double f = dot(p.u, p.v);
      const double g = dot(p.v, p.v);
      const bool stay_u = (q.at[0] <= lo_[0] && gu >= 0.0) || (q.at[0] >= hi_[0] && gu <= 0.0);
      const bool stay_v = (q.at[1] <= lo_[1] && gv >= 0.0) || (q.at[1] >= hi_[1] && gv <= 0.0);
      const double det = e * g - f * f;
      double step[2] = {0.0, 0.0};
      if (!stay_u && !stay_v && det > 1e-14 * e * g) {
        step[0] = (f * gv - g * gu) / det;
        step[1] = (f * gu - e * gv) / det;
      } else {
        step[0] = !stay_u && e > 0.0 ? -gu / e : 0.0;
```
*… 320 more lines: [src/brep/patch_trim.cpp:73-472](vscode://file/C:/Users/3agamawy/fieldgeom/src/brep/patch_trim.cpp:73)*
<!-- context:end -->

## Connections
- [[dot-PatchTracer()]] - `method` [EXTRACTED]
- [[dot-add()_14]] - `method` [EXTRACTED]
- [[dot-at_side()]] - `method` [EXTRACTED]
- [[dot-follow()_1]] - `method` [EXTRACTED]
- [[dot-join()_3]] - `method` [EXTRACTED]
- [[dot-run()_15]] - `method` [EXTRACTED]
- [[dot-scaled()]] - `method` [EXTRACTED]
- [[dot-settle()_2]] - `method` [EXTRACTED]
- [[dot-simplify()]] - `method` [EXTRACTED]
- [[dot-straight()]] - `method` [EXTRACTED]
- [[dot-stray()]] - `method` [EXTRACTED]
- [[dot-to_its_side()]] - `method` [EXTRACTED]
- [[dot-walk()_2]] - `method` [EXTRACTED]
- [[PatchFace]] - `references` [EXTRACTED]
- [[PatchSurface]] - `references` [EXTRACTED]
- [[Sample_2]] - `contains` [EXTRACTED]
- [[closed_]] - `defines` [EXTRACTED]
- [[hi_]] - `defines` [EXTRACTED]
- [[lo_]] - `defines` [EXTRACTED]
- [[near_]] - `defines` [EXTRACTED]
- [[patch_trim.cpp]] - `contains` [EXTRACTED]
- [[pieces__1]] - `defines` [EXTRACTED]
- [[point_]] - `defines` [EXTRACTED]
- [[samples_]] - `defines` [EXTRACTED]
- [[sense_]] - `defines` [EXTRACTED]
- [[size_t_11]] - `references` [EXTRACTED]
- [[vector_32]] - `references` [EXTRACTED]

#graphify/code #graphify/EXTRACTED #community/Community_155